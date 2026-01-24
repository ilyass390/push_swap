/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_part5.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 16:37:19 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/24 16:37:50 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_element	*find_target_above(t_stack *a, int value)
{
	t_element	*tmp;
	t_element	*target;
	int			min_diff;
	int			diff;

	tmp = a->first;
	target = NULL;
	min_diff = INT_MAX;
	while (tmp)
	{
		if (tmp->value > value)
		{
			diff = tmp->value - value;
			if (diff < min_diff)
			{
				min_diff = diff;
				target = tmp;
			}
		}
		tmp = tmp->next;
	}
	return (target);
}

t_element	*find_min_element(t_stack *a)
{
	t_element	*tmp;
	t_element	*min;

	tmp = a->first;
	min = tmp;
	while (tmp)
	{
		if (tmp->value < min->value)
			min = tmp;
		tmp = tmp->next;
	}
	return (min);
}

int	get_element_position(t_stack *a, t_element *target)
{
	t_element	*tmp;
	int			pos;

	tmp = a->first;
	pos = 0;
	while (tmp)
	{
		if (tmp == target)
			return (pos);
		tmp = tmp->next;
		pos++;
	}
	return (0);
}

int	find_target_position(t_stack *a, int value)
{
	t_element	*target;

	target = find_target_above(a, value);
	if (!target)
		target = find_min_element(a);
	return (get_element_position(a, target));
}

int	calculate_cost_b(int pos_in_b, int size_b)
{
	int	cost;

	if (pos_in_b <= size_b / 2)
		cost = pos_in_b;
	else
		cost = -(size_b - pos_in_b);
	return (cost);
}
