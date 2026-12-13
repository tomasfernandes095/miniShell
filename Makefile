NAME = myshell.exe
CC = gcc
CFLAGS = -Wall -Wextra -g

SRCS = srcs/main.c \
       srcs/parser/parser.c \
       srcs/executor/executor.c \
       srcs/build/builtins.c \
       srcs/history/history.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

clean:
	del /f /q $(subst /,\,$(OBJS)) 2>nul

fclean: clean
	del /f /q $(NAME) 2>nul

re: fclean all

.PHONY: all clean fclean re