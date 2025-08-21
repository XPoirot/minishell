#ifndef PARSER_H
# define PARSER_H

#include "lexer.h"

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

t_cmd *parser(t_token *tokens);

#endif