# color not rgb  mettre HSL 

NAME = fractol

INCLUDE = fractol.h

CFLAGS = -Wall -Werror -Wextra -g3 -fsanitize=address

SRCS =	fractol.c	\
		hook.c		\
		init.c		\
		utils.c		\

OBJ = $(SRCS:.c=.o)


all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -g3 -fsanitize=address -lmlx -framework OpenGL -framework AppKit -o $(NAME)

%.o: %.c
	$(CC) -Wall -Wextra -Werror -Imlx -c $< -o $@

clean :
	rm  -rf $(OBJ)

fclean : clean
	rm -rf $(NAME)

re : fclean all

.PHONY: all clean fclean re
