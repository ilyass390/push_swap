/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/27 16:39:28 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/01 20:59:50 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H

#define PUSH_SWAP_H

#include <stdlib.h>
#include <unistd.h>
#include <limits.h>

typedef struct s_element
{
    int             value;
    int             index;
    struct s_element  *next;
    struct s_element  *prev;
}   t_element;

typedef struct s_stack
{
    t_element *first;
    t_element *last;
    size_t size;
} t_stack;

void	*ft_calloc(size_t count, size_t size);
size_t	ft_strlen(const char *str);
size_t	ft_strlcpy(char *dst, const char *src, size_t size);
char	*ft_strjoin(char const *s1, char const *s2);
char	*ft_substr(char const *s, unsigned int start, size_t len);
char	*ft_strdup(const char *s1);
void	*ft_memcpy(void *dest, const void *src, size_t n);
int	ft_isspace(int c);
char	**ft_split(char const *s, char c);
int	ft_isdigit(int c);

t_stack	*create_stack();
t_element	*create_element(int value);
void	push_back(t_stack *stack, t_element *elem);
void s(t_stack *stack);
void	push(t_stack *a, t_stack *b);
void reverse_rotate(t_stack *stack);
void rotate(t_stack *stack);
#endif 