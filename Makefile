CC = cc
FLAGS = -Wall -Wextra -Werror
HEADER = push_swap.h 
NAME = push_swap
SRC = main.c stack_functions.c ft_atol.c ft_split.c utils.c parsing.c \
	build_lis_mark.c calculate_costs.c exec_moves.c find_chepest_element.c \
	get_lis.c indexes.c lis_arrays.c operations.c operations_2.c operations_3.c \
	parsing_2.c rotations.c sort_cases_1.c sort_cases_2.c stack_functions_2.c \
	target_finder.c utils_2.c utils_3.c push_a_and_b.c
OBJ = $(SRC:.c=.o)


all :$(NAME)

$(NAME): $(OBJ)
	$(CC) $(FLAGS) $^ -o $@

%.o : %.c $(HEADER)
	$(CC) $(FLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -rf $(NAME)

re : fclean all

.PHONY: all clean fclean re 