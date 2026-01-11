/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/27 16:39:28 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/11 02:20:21 by iamessag         ###   ########.fr       */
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

void assign_indices(t_stack *stack);

t_stack					*create_stack(void);
t_element				*create_element(int value);
void					push_back(t_stack *stack, t_element *elem);
void					s(t_stack *stack);
void					push(t_stack *a, t_stack *b);

#endif
