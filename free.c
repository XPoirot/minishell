#include "minishell.h"

void free_tokens(t_token *tokens)
{
    t_token *tmp;

    while (tokens)
    {
        tmp = tokens->next;
        if (tokens->type == TOKEN_WORD && tokens->value)
            free(tokens->value);
        free(tokens);
        tokens = tmp;
    }
}

void free_cmds(t_cmd *cmds)
{
    t_cmd *tmp;
    int i;

    while (cmds)
    {
        tmp = cmds->next;
        if (cmds->argv)
        {
            for (i = 0; cmds->argv[i]; i++)
                free(cmds->argv[i]);
            free(cmds->argv);
        }
        if (cmds->input)
            free(cmds->input);
        if (cmds->output)
            free(cmds->output);
        free(cmds);

        cmds = tmp;
    }
}