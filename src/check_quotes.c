#include "minishell.h"

bool has_unclosed_quotes(char *str)
{
    bool in_single;
    bool in_double;
    char *ptr;

    in_single = false;
    in_double = false;
    ptr = str;
    while (*ptr)
    {
        if (*ptr == '\'' && !in_double)
            in_single = !in_single;
        else if (*ptr == '\"' && !in_single)
            in_double = !in_double;
        ptr++;
    }
    if (in_single || in_double)
    {
        write(STDERR_FILENO, "MiniShell: syntax error: quotes not closed\n", 43);
        free(str);
        return (true);
    }
    return (false);
}