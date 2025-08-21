#include "minishell.h"

int handle_input(t_cmd *cmd)
{
    int fd;

    if (cmd->is_heredoc)
    {
        if (dup2(cmd->heredoc_fd, STDIN_FILENO) == -1)
            return (perror("dup2 heredoc"), close(cmd->heredoc_fd), 1);
        close(cmd->heredoc_fd);
        return (0);
    }
    else if (cmd->input)
    {
        fd = open(cmd->input, O_RDONLY);
        if (fd == -1)
            return (perror(cmd->input), 1);
        if (dup2(fd, STDIN_FILENO) == -1)
            return (perror("dup2 input"), close(fd), 1);
        close(fd);
    }
    return (0);
}

int handle_output(t_cmd *cmd)
{
    int fd;
    int flags;

    if (!cmd->output)
        return (0);
    flags = O_WRONLY | O_CREAT;
    if (cmd->append)
        flags |= O_APPEND;
    else
        flags |= O_TRUNC;
    fd = open(cmd->output, flags, 0644);
    if (fd == -1)
        return (perror(cmd->output), 1);
    if (dup2(fd, STDOUT_FILENO) == -1)
        return (perror("dup2 output"), close(fd), 1);
    close(fd);
    return (0);
}

int handle_redirections(t_cmd *cmd)
{
    if (handle_input(cmd))
        return (1);
    if (handle_output(cmd))
        return (1);
    return (0);
}

void exec_child(t_cmd *cmd, int prev_fd, int pipefd[2],
                int has_next, char **envp)
{
    char *path;

    if (prev_fd != -1)
    {
        if (dup2(prev_fd, STDIN_FILENO) == -1)
            exit_error("dup2 prev_fd");
        close(prev_fd);
    }
    if (has_next)
    {
        close(pipefd[0]);
        if (dup2(pipefd[1], STDOUT_FILENO) == -1)
            exit_error("dup2 pipe write");
        close(pipefd[1]);
    }
    if (handle_redirections(cmd))
        exit(1);

    path = get_cmd_path(cmd->argv[0], envp);
    if (!path)
    {
        perror(cmd->argv[0]);
        exit(1);
    }
    execve(path, cmd->argv, envp);
    perror(cmd->argv[0]);
    free(path);
    exit(1);
}

int exec_parent(t_cmd *cmd, int prev_fd, int pipefd[2], int has_next)
{
    if (prev_fd != -1)
        close(prev_fd);
    if (has_next)
    {
        close(pipefd[1]);
        return (pipefd[0]);
    }
    return (-1);
}

void wait_for_all(void)
{
    int status;

    while (wait(&status) > 0)
        ;
}

int exec_pipeline(t_cmd *cmd, char **envp)
{
    int pipefd[2];
    int prev_fd;
    pid_t pid;
    int has_next;
    int is_single_builtin;

    prev_fd = -1;
    while (cmd)
    {
        has_next = 0;
        if (cmd->next)
            has_next = 1;
        is_single_builtin = 0;
        if (is_builtin(cmd->argv[0]) && !has_next && prev_fd == -1)
            is_single_builtin = 1;
        if (is_single_builtin)
        {
            if (handle_redirections(cmd))
                return (1);
            return (exec_builtin(cmd, envp));
        }
        if (has_next)
        {
            if (pipe(pipefd) == -1)
                return (perror("pipe"), 1);
        }
        pid = fork();
        if (pid == -1)
            return (perror("fork"), 1);
        if (pid == 0)
        {
            if (is_builtin(cmd->argv[0]))
                exit(exec_builtin(cmd, envp));
            exec_child(cmd, prev_fd, pipefd, has_next, envp);
            exit(1);
        }
        prev_fd = exec_parent(cmd, prev_fd, pipefd, has_next);
        cmd = cmd->next;
    }
    wait_for_all();
    return (0);
}
