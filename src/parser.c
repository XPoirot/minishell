#include "minishell.h"

static t_cmd *new_cmd(void)
{
    t_cmd *cmd = malloc(sizeof(t_cmd));
    if (!cmd)
        return (NULL);
    cmd->argv = NULL;
    cmd->input = NULL;
    cmd->output = NULL;
    cmd->append = 0;
    cmd->next = NULL;
    cmd->is_heredoc = 0;
    cmd->heredoc_fd = -1;
    cmd->heredoc_delimiter = NULL;
    return (cmd);
}

static int count_args(t_token *token)
{
    int count = 0;

    while (token && token->type != TOKEN_PIPE)
    {
        if (token->type == TOKEN_WORD)
            count++;
        else if (token->type == TOKEN_REDIR_IN || token->type == TOKEN_REDIR_OUT || token->type == TOKEN_REDIR_APPEND || token->type == TOKEN_HEREDOC)
            token = token->next;
        token = token->next;
    }
    return (count);
}

static void fill_cmd(t_cmd *cmd, t_token **token_ptr)
{
    t_token *token = *token_ptr;
    int argc = count_args(token);
    int i = 0;

    cmd->argv = malloc(sizeof(char *) * (argc + 1));
    if (!cmd->argv)
        return ;

    while (token && token->type != TOKEN_PIPE)
    {
        if (token->type == TOKEN_WORD)
            cmd->argv[i++] = strdup(token->value);
        else if (token->type == TOKEN_REDIR_IN)
        {
            token = token->next;
            if (token && token->type == TOKEN_WORD)
                cmd->input = strdup(token->value);
        }
        else if (token->type == TOKEN_REDIR_OUT || token->type == TOKEN_REDIR_APPEND)
        {
            cmd->append = (token->type == TOKEN_REDIR_APPEND);
            token = token->next;
            if (token && token->type == TOKEN_WORD)
                cmd->output = strdup(token->value);
        }
        else if (token->type == TOKEN_HEREDOC)
        {
            cmd->is_heredoc = 1;
            token = token->next;
            if (token && token->type == TOKEN_WORD)
                cmd->heredoc_delimiter = strdup(token->value);
        }
        token = token->next;
    }
    cmd->argv[i] = NULL;
    if (token && token->type == TOKEN_PIPE)
        token = token->next;
    *token_ptr = token;
}


t_cmd *parser(t_token *tokens)
{
    t_cmd   *head = NULL;
    t_cmd   *tail = NULL;
    t_cmd   *new;
    t_token *current = tokens;

    while (current)
    {
        new = new_cmd();
        if (!new)
            return (NULL);
        fill_cmd(new, &current);
        if (!head)
            head = new;
        else
            tail->next = new;
        tail = new;
    }
    return (head);
}