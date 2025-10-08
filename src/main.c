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
	char **my_env;

	init_signals();
	my_env = copy_env(envp);

	(void)argc;
	(void)argv;
	while (1)
	{
		line = readline("MiniShell> ");
		if (!line)
			break;
		if (has_unclosed_quotes(line))
			continue ;
		if (ft_strcmp(line, "exit") == 0)
		{
			free(line);
			break;
		}
		if (!is_empty_line(line))
		{
			add_history(line);
			process_line(line, my_env);
		}
		free(line);
	}
	rl_clear_history();
	return (0);
}