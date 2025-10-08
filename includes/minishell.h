#ifndef MINISHELL_H
#define MINISHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>

typedef enum e_token_type
{
    TOKEN_WORD,
    TOKEN_PIPE,
    TOKEN_REDIR_IN,
    TOKEN_REDIR_OUT,
    TOKEN_REDIR_APPEND,
    TOKEN_HEREDOC
}   t_token_type;

typedef struct s_token
{
    t_token_type    type;
    char           *value;
    struct s_token  *next;
}   t_token;

typedef struct s_cmd {
    char **argv; 
    char *input;         
    char *output;
    int append;
    int is_heredoc;
    int heredoc_fd;
    char *heredoc_delimiter;                
    struct s_cmd *next;
} t_cmd;

bool check_syntax(t_token *tokens);
char **ft_split(char const *s, char c);
int ft_strncmp(char *s1, char *s2, size_t n);
size_t ft_strlen(const char *s);
char *ft_strjoin(const char *s1, const char *s2);
char *ft_strchr(const char *s, int c);
char *ft_strdup(const char *s);
char *get_cmd_path(char *cmd, char **envp);
void exit_error(char *msg);
int ft_isspace(char c);
int exec_pipeline(t_cmd *cmd, char **envp);
void ft_putstr_fd(char *s, int fd);
int exec_parent(t_cmd *cmd, int prev_fd, int pipefd[2], int has_next);
void wait_for_all(void);
void free_tokens(t_token *tokens);
void free_cmds(t_cmd *cmds);
int ft_strcmp(const char *s1, const char *s2);
int setup_heredocs(t_cmd *cmds);
int	is_builtin(const char *cmd);
int exec_builtin(t_cmd *cmd, char **envp);
int builtin_echo(int argc, char **argv);
bool has_unclosed_quotes(char *str);
t_cmd *parser(t_token *tokens);
t_token *lexer(const char *line);
void init_signals(void);
char **copy_env(char **envp);

#endif