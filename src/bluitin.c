#include "minishell.h"

int builtin_pwd(void)
{
    char *cwd;

    cwd = getcwd(NULL, 0);
    if (!cwd)
    {
        perror("pwd");
        return (1);
    }
    printf("%s\n", cwd);
    free(cwd);
    return (0);
}

int builtin_cd(char **argv)
{
    char *path;
    char *home;

    if (!argv[1])
    {
        home = getenv("HOME");
        if (!home)
        {
            write(2, "cd: HOME not set\n", 17);
            return (1);
        }
        path = home;
    }
    else
        path = argv[1];
    if (chdir(path) != 0)
    {
        perror("cd");
        return (1);
    }
    return (0);
}

int builtin_env(char **envp)
{
    int i = 0;

    while (envp && envp[i])
    {
        printf("%s\n", envp[i]);
        i++;
    }
    return 0;
}


int is_builtin(const char *cmd)
{
    return (ft_strcmp(cmd, "exit") == 0
        || ft_strcmp(cmd, "cd") == 0
        || ft_strcmp(cmd, "pwd") == 0
        || ft_strcmp(cmd, "echo") == 0
        || ft_strcmp(cmd, "export") == 0
        || ft_strcmp(cmd, "unset") == 0
        || ft_strcmp(cmd, "env") == 0);
}

static int get_argc(char **argv)
{
    int i = 0;
    while (argv && argv[i])
        i++;
    return i;
}


int exec_builtin(t_cmd *cmd, char **envp)
{
    if (!ft_strcmp(cmd->argv[0], "cd"))
        return (builtin_cd(cmd->argv));
    if (!ft_strcmp(cmd->argv[0], "pwd"))
        return (builtin_pwd());
    if (!ft_strcmp(cmd->argv[0], "echo"))
        return (builtin_echo(get_argc(cmd->argv), cmd->argv));
    if (!ft_strcmp(cmd->argv[0], "env"))
        return (builtin_env(envp));
    //if (!ft_strcmp(cmd->argv[0], "export"))
    //    return (built)
    return (1);
}