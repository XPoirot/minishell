#include "minishell.h"

static void *free_split(char **strs, size_t count)
{
    size_t i;

    i = 0;
    while (i < count)
    {
        free(strs[i]);
        i++;
    }
    free(strs);
    return (NULL);
}

static size_t count_word(char const *str, char c)
{
    size_t count;
    int x;

    count = 0;
    x = 0;
    while (*str)
    {
        if (*str != c && x == 0)
        {
            x = 1;
            count++;
        }
        else if (*str == c)
            x = 0;
        str++;
    }
    return (count);
}

static char *write_word(char const *str, char c)
{
    size_t i;
    size_t size;
    char *word;

    size = 0;
    while (str[size] && str[size] != c)
        size++;
    if (!size)
        return (NULL);
    word = (char *)malloc(sizeof(char) * (size + 1));
    if (!word)
        return (NULL);
    i = 0;
    while (i < size)
    {
        word[i] = str[i];
        i++;
    }
    word[i] = '\0';
    return (word);
}

char **ft_split(char const *s, char c)
{
    size_t i;
    size_t word;
    char **result;

    if (s == NULL)
        return (NULL);
    result = (char **)malloc(sizeof(char *) * (count_word(s, c) + 1));
    if (!result)
        return (NULL);
    i = 0;
    word = 0;
    while (s[i] && word < count_word(s, c))
    {
        while (s[i] && s[i] == c)
            i++;
        result[word] = write_word(s + i, c);
        if (!result[word])
            return (free_split(result, word));
        i += ft_strlen(result[word]);
        word++;
    }
    result[word] = 0;
    return (result);
}