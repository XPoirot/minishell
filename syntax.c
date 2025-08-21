#include "minishell.h"

static void print_syntax_error(const char *token_str)
{
	write(2, "minishell: syntax error near unexpected token `", 47);
	write(2, token_str, strlen(token_str));
	write(2, "'\n", 2);
}

static int is_redirection(t_token *token)
{
	return (token->type == TOKEN_REDIR_IN || token->type == TOKEN_REDIR_OUT || token->type == TOKEN_REDIR_APPEND || token->type == TOKEN_HEREDOC);
}

bool check_syntax(t_token *tokens)
{
	t_token *curr;

	if (!tokens)
		return (1);
	if (tokens->type == TOKEN_PIPE)
	{
		print_syntax_error("|");
		return (0);
	}
	curr = tokens;
	while (curr)
	{
		if (curr->type == TOKEN_PIPE)
		{
			if (!curr->next)
			{
				print_syntax_error("newline");
				return (0);
			}
			if (curr->next->type == TOKEN_PIPE)
			{
				print_syntax_error("|");
				return (0);
			}
		}
		else if (is_redirection(curr))
		{
			if (!curr->next)
			{
				print_syntax_error("newline");
				return (0);
			}
			if (curr->next->type != TOKEN_WORD)
			{
				if (curr->next->value)
					print_syntax_error(curr->next->value);
				else
					print_syntax_error("newline");
				return (0);
			}
		}
		curr = curr->next;
	}
	return (1);
}
