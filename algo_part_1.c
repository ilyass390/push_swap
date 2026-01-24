/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_part1.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 16:32:15 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/24 16:33:10 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	assign_indices(t_stack *stack)
{
	t_element	*elem;
	t_element	*tmp;
	int			i;
	int			count;

	count = 0;
	i = 0;
	elem = stack->first;
	while (i < (int)stack->size)
	{
		tmp = stack->first;
		count = 0;
		while (tmp)
		{
			if (elem->value > tmp->value)
				count++;
			tmp = tmp->next;
		}
		elem->index = count;
		elem = elem->next;
		i++;
	}
}

int	*alocate_arrays(size_t size, int **lis_len, int **previous, int **in_lis)
{
	*lis_len = malloc(sizeof(int) * size);
	if (!*lis_len)
		return (NULL);
	*previous = malloc(sizeof(int) * size);
	if (!*previous)
		return (free(*lis_len), NULL);
	*in_lis = malloc(sizeof(int) * size);
	if (!*in_lis)
		return (free(*lis_len), free(*previous), NULL);
	return (*in_lis);
}

int	get_max_index(int *lis_len, int size)
{
	int	i;
	int	max_index;
	int	max_value;

	i = 0;
	max_index = 0;
	max_value = lis_len[0];
	while (i < size)
	{
		if (lis_len[i] > max_value)
		{
			max_value = lis_len[i];
			max_index = i;
		}
		i++;
	}
	return (max_index);
}

void	initialize_lis_arrays(int *lis_len, int *previous, int *in_lis,
		int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		lis_len[i] = 1;
		previous[i] = -1;
		in_lis[i] = 0;
		i++;
	}
}

int	*extract_indices(t_stack *stack)
{
	int			*indices;
	t_element	*tmp;
	int			i;

	indices = malloc(sizeof(int) * stack->size);
	if (!indices)
		return (NULL);
	i = 0;
	tmp = stack->first;
	while (i < (int)stack->size)
	{
		indices[i] = tmp->index;
		tmp = tmp->next;
		i++;
	}
	return (indices);
}
