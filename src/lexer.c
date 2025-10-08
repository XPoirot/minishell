#include "minishell.h"

static int is_space(char c)
{
    return (c == ' ' || c == '\t' || c == '\n');
}

static int is_quote(char c)
{
    return (c == '\'' || c == '"');
}

static char *ft_strndup(const char *src, int len)
{
    int i;

    i = 0;
    char *res = malloc(len + 1);
    if (!res)
        return (NULL);
    while (i < len)
    {
        res[i] = src[i];
        i++;
    }
    res[len] = '\0';
    return (res);
}

static t_token *new_token(t_token_type type, char *val)
{
    t_token *tok;

    tok = malloc(sizeof(t_token));
    tok->type = type;
    tok->value = val;
    tok->next = NULL;
    return (tok);
}

static void token_add_back(t_token **list, t_token *new)
{
    t_token *cur;
    if (!*list)
    {
        *list = new;
        return;
    }
    cur = *list;
    while (cur->next)
        cur = cur->next;
    cur->next = new;
}

static char	*parse_word(const char **line)
{
	char		*word;
	char		quote;
	int			i;

	i = 0;
	if ((*line)[0] == '"' || (*line)[0] == '\'')
	{
		quote = (*line)[0];
		i++;
		while ((*line)[i] && (*line)[i] != quote)
			i++;
		if ((*line)[i] == quote)
			i++;
		word = ft_strndup(*line, i);
		*line += i;
		return (word);
	}
	while ((*line)[i] && (*line)[i] != ' ' && (*line)[i] != '\t' && (*line)[i] != '\n'
		&& (*line)[i] != '|' && (*line)[i] != '<' && (*line)[i] != '>')
		i++;
	word = ft_strndup(*line, i);
	*line += i;
	return (word);
}

t_token *lexer(const char *line)
{
    t_token *tokens = NULL;
    char *word;

    while (*line)
    {
        if (is_space(*line))
        {
            line++;
            continue;
        }
        if (*line == '|')
        {
            token_add_back(&tokens, new_token(TOKEN_PIPE, "|"));
            line++;
        }
        else if (*line == '<')
        {
            if (line[1] == '<')
            {
                token_add_back(&tokens, new_token(TOKEN_HEREDOC, "<<"));
                line += 2;
            }
            else
            {
                token_add_back(&tokens, new_token(TOKEN_REDIR_IN, "<"));
                line++;
            }
        }
        else if (*line == '>')
        {
            if (line[1] == '>')
            {
                token_add_back(&tokens, new_token(TOKEN_REDIR_APPEND, ">>"));
                line += 2;
            }
            else
            {
                token_add_back(&tokens, new_token(TOKEN_REDIR_OUT, ">"));
                line++;
            }
        }
        else
        {
            word = parse_word(&line);
            token_add_back(&tokens, new_token(TOKEN_WORD, word));
        }
    }
    return (tokens);
}