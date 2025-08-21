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
#include "lexer.h"
#include "parser.h"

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
char *get_complete_command(void);
int builtin_echo(int argc, char **argv);

#endif