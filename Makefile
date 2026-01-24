CC = cc
FLAGS = -g -Wall -Wextra -Werror
HEADER = push_swap.h 
NAME = push_swap
SRC = main.c stack_functions.c ./utils/ft_atol.c \
	./utils/ft_split.c ./utils/utils.c parsing.c \
	index_assignment.c lis_calculation.c rotation_search.c \
	lis_marking.c cost_calculation.c move_execution.c \
	final_rotation.c sorting_small.c \
	operations.c operations_2.c operations_3.c \
	parsing_2.c stack_functions_2.c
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

.PHONY: all clean fclean re 