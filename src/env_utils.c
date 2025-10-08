#include "minishell.h"

char **copy_env(char **envp)
{
    int i = 0;
    while (envp[i])
        i++;

    char **new_env = malloc(sizeof(char *) * (i + 1));
    if (!new_env)
        return NULL;

    for (int j = 0; j < i; j++)
    {
        new_env[j] = malloc(strlen(envp[j]) + 1);
        if (!new_env[j])
        {
            // Ici tu devrais libérer ce qui a été alloué avant
            for (int k = 0; k < j; k++)
                free(new_env[k]);
            free(new_env);
            return NULL;
        }
        strcpy(new_env[j], envp[j]);
    }
    new_env[i] = NULL;
    return new_env;
}
