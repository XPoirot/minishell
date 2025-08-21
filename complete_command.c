#include "minishell.h"

static bool has_unclosed_quotes(const char *line)
{
    int i;
    bool in_single;
    bool in_double;

    i = 0;
    in_single = false;
    in_double = false;
    while (line[i])
    {
        if (line[i] == '\'' && !in_double)
            in_single = !in_single;
        else if (line[i] == '"' && !in_single)
            in_double = !in_double;
        i++;
    }
    return (in_single || in_double);
}

static char *join_with_newline(char *s1, char *s2)
{
    char *tmp = ft_strjoin(s1, "\n");
    if (!tmp)
        return (NULL);
    char *result = ft_strjoin(tmp, s2);
    free(tmp);
    return (result);
}

char *get_complete_command(void)
{
    char *cmd = readline("minishell> ");
    if (!cmd)
        return NULL;

    while (has_unclosed_quotes(cmd))
    {
        char *next = readline("> ");
        if (!next)
        {
            free(cmd);
            printf("minishell: unexpected EOF while looking for matching quote\n");
            return NULL;
        }
        char *tmp = join_with_newline(cmd, next);
        free(cmd);
        free(next);
        cmd = tmp;
    }
    return cmd;
}