/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/27 16:39:28 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/22 16:09:17 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H

# define PUSH_SWAP_H

# include <limits.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_element
{
	int					value;
	int					index;
	struct s_element	*next;
	struct s_element	*prev;
}						t_element;

typedef struct s_stack
{
	t_element			*first;
	t_element			*last;
	size_t				size;
}						t_stack;

typedef struct s_cost
{
	int					cost_a;
	int					cost_b;
	int					total;
	int					use_rr;
}						t_cost;

typedef struct s_rotation_data
{
	int	best_len;
	int	best_rot;
	int	*best_in_lis;
}	t_rotation_data;

int						is_valid(int ac, char *av[]);
int						is_valid_string(char *str);
int						is_empty(char *str);
void					*ft_calloc(size_t count, size_t size);
size_t					ft_strlen(const char *str);
size_t					ft_strlcpy(char *dst, const char *src, size_t size);
char					*ft_strjoin(char const *s1, char const *s2);
char					*ft_substr(char const *s, unsigned int start,
							size_t len);
char					*ft_strdup(const char *s1);
void					*ft_memcpy(void *dest, const void *src, size_t n);
int						ft_isspace(int c);
char					**ft_split(char const *s, char c);
int						ft_isdigit(int c);
int						ft_atol(const char *str, long *res);
void					error_exit(void);
int						check_duplicate(t_stack *stack, long value);
void					process_number(t_stack *stack, char *str, char **split);
void					process_argument(t_stack *stack, char *arg);
t_stack					*parse_and_fill_stack(int ac, char **av);
void					free_split(char **split);
void					free_stacks(t_stack *stack);

void					assign_indices(t_stack *stack);
int						*alocate_arrays(size_t size, int **lis_len,
							int **previous, int **in_lis);
int						get_max_index(int *lis_len, int size);
int						*calculate_lis_from_indices(int *indices, int size,
							int *lis_length);
int						*extract_indices(t_stack *stack);
int						*create_rotated_view(int *indices, int size,
							int rotation);
int						find_index_zero_position(t_stack *stack);
int						try_rotation(int *indices, int size, int rotation,
							int **out_in_lis);
void					find_best_rotation(t_stack *stack, int *best_rot,
							int **best_in_lis, int *best_len);
int						*get_circular_lis(t_stack *stack, int *lis_length,
							int *rotation_needed);
void					push_non_lis_to_b(t_stack *a, t_stack *b,
							int *lis_mark);
int						find_target_position(t_stack *a, int value);
t_cost					calculate_cost(t_stack *a, t_stack *b, int pos_in_b,
							int value);
int						find_cheapest_element(t_stack *a, t_stack *b,
							t_cost *cheapest_cost);
void					execute_move(t_stack *a, t_stack *b, t_cost cost);
void					push_all_back_to_a(t_stack *a, t_stack *b);
void					rotate_to_min(t_stack *a);
void					sort_5(t_stack *a, t_stack *b);
void					push_min_to_b(t_stack *a, t_stack *b);
void					sort_3(t_stack *a);
void					sort_2(t_stack *a);
int						is_sorted(t_stack *a);
int						*build_lis_mark(t_stack *a, int *in_lis);

t_stack					*create_stack(void);
t_element				*create_element(int value);
void					push_back(t_stack *stack, t_element *elem);
void					s(t_stack *stack);
void					push(t_stack *a, t_stack *b);
void					rotate(t_stack *stack);
void					reverse_rotate(t_stack *stack);

void					sa(t_stack *a);
void					sb(t_stack *b);
void					ss(t_stack *a, t_stack *b);
void					pa(t_stack *a, t_stack *b);
void					pb(t_stack *a, t_stack *b);
void					ra(t_stack *a);
void					rb(t_stack *b);
void					rr(t_stack *a, t_stack *b);
void					rra(t_stack *a);
void					rrb(t_stack *b);
void					rrr(t_stack *a, t_stack *b);

#endif
