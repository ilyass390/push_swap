/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   indexes.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 20:01:09 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/27 17:13:25 by iamessag         ###   ########.fr       */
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

int	find_index_zero_position(t_stack *stack)
{
	t_element	*tmp;
	int			pos;

	tmp = stack->first;
	pos = 0;
	while (tmp)
	{
		if (tmp->index == 0)
			return (pos);
		tmp = tmp->next;
		pos++;
	}
	return (0);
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
