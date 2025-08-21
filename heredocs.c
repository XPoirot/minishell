#include "minishell.h"

static int handle_heredoc(char *delimiter)
{
	int pipefd[2];
	char *line;

	if (pipe(pipefd) == -1)
	{
		perror("pipe");
		return (-1);
	}
	while (1)
	{
		line = readline("> ");
		if (!line || ft_strcmp(line, delimiter) == 0)
			break;
		write(pipefd[1], line, ft_strlen(line));
		write(pipefd[1], "\n", 1);
		free(line);
	}
	free(line);
	close(pipefd[1]);
	return (pipefd[0]);
}

int setup_heredocs(t_cmd *cmds)
{
	t_cmd *cmd = cmds;
	int fd;

	while (cmd)
	{
		if (cmd->is_heredoc && cmd->heredoc_delimiter)
		{
			fd = handle_heredoc(cmd->heredoc_delimiter);
			if (fd < 0)
				return (0);
			cmd->heredoc_fd = fd;
		}
		cmd = cmd->next;
	}
	return (1);
}
