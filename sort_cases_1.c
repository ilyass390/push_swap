/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_cases_1.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 16:42:05 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/24 16:42:46 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	find_min_position(t_stack *a)
{
	t_element	*tmp;
	t_element	*min;
	int			pos;
	int			min_pos;

	tmp = a->first;
	min = tmp;
	min_pos = 0;
	pos = 0;
	while (tmp)
	{
		if (tmp->value < min->value)
		{
			min = tmp;
			min_pos = pos;
		}
		tmp = tmp->next;
		pos++;
	}
	return (min_pos);
}

void	rotate_forward_to_pos(t_stack *a, int target_pos)
{
	int	i;

	i = 0;
	while (i < target_pos)
	{
		ra(a);
		i++;
	}
}

void	rotate_backward_to_pos(t_stack *a, int target_pos)
{
	int	i;
	int	size;

	i = target_pos;
	size = a->size;
	while (i < size)
	{
		rra(a);
		i++;
	}
}

void	rotate_to_min(t_stack *a)
{
	int	min_pos;
	int	half_size;

	if (!a || a->size == 0)
		return ;
	min_pos = find_min_position(a);
	half_size = a->size / 2;
	if (min_pos <= half_size)
		rotate_forward_to_pos(a, min_pos);
	else
		rotate_backward_to_pos(a, min_pos);
}

int	is_sorted(t_stack *a)
{
	t_element	*tmp;

	tmp = a->first;
	while (tmp && tmp->next)
	{
		if (tmp->index > tmp->next->index)
			return (0);
		tmp = tmp->next;
	}
	return (1);
}
