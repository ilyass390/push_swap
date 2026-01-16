CC = cc
FLAGS = -Wall -Wextra -Werror
HEADER = push_swap.h 
NAME = push_swap
SRC = main.c stack_functions.c ./utils/ft_atol.c \
		./utils/ft_split.c ./utils/utils.c parsing.c \
		algo.c operations.c
OBJ = $(SRC:.c=.o)


all :$(NAME)

$(NAME): $(OBJ)
	$(CC) $(FLAGS) $^ -o $@

%.o : %.c $(HEADER)
	$(CC) $(FLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ)

fclean: clean
	rm -rf $(NAME)

re : fclean all

.PHONY: clean 