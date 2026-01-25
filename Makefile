CC = cc
FLAGS = -g -Wall -Wextra -Werror
HEADER = push_swap.h 
NAME = push_swap
SRC = main.c stack_functions.c ft_atol.c ft_split.c utils.c parsing.c \
	algo_part_1.c algo_part_2.c algo_part_3.c algo_part_4.c \
	algo_part_5.c algo_part_6.c algo_part_7.c algo_part_8.c \
	operations.c operations_2.c operations_3.c \
	parsing_2.c stack_functions_2.c utils_2.c utils_3.c \
	sort_cases_1.c sort_cases_2.c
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