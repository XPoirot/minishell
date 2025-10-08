#include "minishell.h"

static bool is_option_n(const char *arg)
{
    int i;

    if (!arg || arg[0] != '-')
        return false;
    i = 1;
    if (arg[i] == '\0')
        return false;
    while (arg[i])
    {
        if (arg[i] != 'n')
            return false;
        i++;
    }
    return true;
}

int builtin_echo(int argc, char **argv)
{
    int i = 1;
    bool n_flag = false;

    while (i < argc && is_option_n(argv[i]))
    {
        n_flag = true;
        i++;
    }

    while (i < argc)
    {
        printf("%s", argv[i]);
        if (i + 1 < argc)
            printf(" ");
        i++;
    }

    if (!n_flag)
        printf("\n");

    return 0;
}
