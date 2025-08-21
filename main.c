#include "minishell.h"

void	exit_error(char *msg)
{
	perror(msg);
	exit(1);
}


static int is_empty_line(char *line)
{
	int i;

	i = 0;
	while (line[i])
	{
		if (!ft_isspace(line[i]))
			return (0);
		i++;
	}
	return (1);
}

static void process_line(char *line, char **envp)
{
	t_token *tokens;
	t_cmd *cmds;

	tokens = lexer(line);
	if (!tokens)
		return;
	cmds = parser(tokens);
	if (!cmds)
		return;
	if (!setup_heredocs(cmds))
	{
		free_tokens(tokens);
		free_cmds(cmds);
		return ;
	}
	exec_pipeline(cmds, envp);
	free_tokens(tokens);
	free_cmds(cmds);
}

int main(int argc, char **argv, char **envp)
{
	char *line;

	(void)argc;
	(void)argv;
	while (1)
	{
		line = get_complete_command();
		if (!line)
			break;
		if (ft_strcmp(line, "exit") == 0)
		{
			free(line);
			break;
		}
		if (!is_empty_line(line))
		{
			add_history(line);
			process_line(line, envp);
		}
		free(line);
	}
	rl_clear_history();
	return (0);
}

