CC      = clang
CFLAGS  = 
NAME    = minishell

SRCS    = $(wildcard *.c)
OBJS    = $(SRCS:.c=.o)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS) -lreadline

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean $(NAME)
