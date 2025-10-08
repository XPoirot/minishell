#include "minishell.h"

static char **extract_paths(char **envp)
{
    while (*envp)
    {
        if (ft_strncmp(*envp, "PATH=", 5) == 0)
            return (ft_split(*envp + 5, ':'));
        envp++;
    }
    return (NULL);
}

static char *build_full_path(char *dir, char *cmd)
{
    char *tmp;
    char *full;

    tmp = ft_strjoin(dir, "/");
    if (!tmp)
        return (NULL);
    full = ft_strjoin(tmp, cmd);
    free(tmp);
    return (full);
}

static void ft_free_split(char **split)
{
    int i;

    if (!split)
        return;
    i = 0;
    while (split[i])
    {
        free(split[i]);
        i++;
    }
    free(split);
}

static char *search_in_paths(char *cmd, char **paths)
{
    char *full_path;
    int i;

    i = 0;
    while (paths[i])
    {
        full_path = build_full_path(paths[i], cmd);
        if (!full_path)
        {
            ft_free_split(paths);
            return (NULL);
        }
        if (access(full_path, X_OK) == 0)
        {
            ft_free_split(paths);
            return (full_path);
        }
        free(full_path);
        i++;
    }
    ft_free_split(paths);
    return (NULL);
}

static bool is_executable_file(const char *path)
{
    struct stat info;
    struct stat target_info;

    if (lstat(path, &info) == -1)
        return (false);
    if (access(path, X_OK) != 0)
        return (false);
    if (!S_ISLNK(info.st_mode))
        return (!S_ISDIR(info.st_mode));
    if (stat(path, &target_info) == -1)
        return (false);
    if (S_ISDIR(target_info.st_mode))
        return (false);
    return (true);
}

char *get_cmd_path(char *cmd, char **envp)
{
    char **paths;

    if (!cmd || !envp)
        return (NULL);
    if (ft_strchr(cmd, '/'))
    {
        if (is_executable_file(cmd))
            return (ft_strdup(cmd));
        return (NULL);
    }
    paths = extract_paths(envp);
    if (!paths)
        return (NULL);
    return (search_in_paths(cmd, paths));
}