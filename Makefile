NAME = pipex

CFILES = mandatory/main.c mandatory/pipex.c mandatory/utils_1.c mandatory/utils_2.c mandatory/ft_make.c

OBJES = $(CFILES:.c=.o)

CFLAGS = -Wall -Wextra -Werror

all: $(NAME)

$(NAME): $(OBJES)
	cc $(CFLAGS) $(OBJES) -o $(NAME)

clean: 
	rm -f $(OBJES)

fclean: clean
	rm -f $(NAME)
	
re: fclean all

phony: all clean fclean re
