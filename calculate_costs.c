/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calculate_costs.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 17:22:21 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/27 17:23:36 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	calculate_cost_b(int pos_in_b, int size_b)
{
	int	cost;

	if (pos_in_b <= size_b / 2)
		cost = pos_in_b;
	else
		cost = -(size_b - pos_in_b);
	return (cost);
}

int	calculate_cost_a(t_stack *a, int value)
{
	int	target_pos;
	int	size_a;
	int	cost;

	target_pos = find_target_position(a, value);
	size_a = a->size;
	if (target_pos <= size_a / 2)
		cost = target_pos;
	else
		cost = -(size_a - target_pos);
	return (cost);
}

int	calculate_total_same_direction(int cost_a, int cost_b)
{
	int	abs_a;
	int	abs_b;

	if (cost_a < 0)
		abs_a = -cost_a;
	else
		abs_a = cost_a;
	if (cost_b < 0)
		abs_b = -cost_b;
	else
		abs_b = cost_b;
	if (abs_a > abs_b)
		return (abs_a);
	return (abs_b);
}

int	calculate_total_different_direction(int cost_a, int cost_b)
{
	int	abs_a;
	int	abs_b;

	if (cost_a < 0)
		abs_a = -cost_a;
	else
		abs_a = cost_a;
	if (cost_b < 0)
		abs_b = -cost_b;
	else
		abs_b = cost_b;
	return (abs_a + abs_b);
}

void	set_cost_direction(t_cost *cost)
{
	if (cost->cost_a >= 0 && cost->cost_b >= 0)
	{
		cost->use_rr = 1;
		cost->total = calculate_total_same_direction(cost->cost_a,
				cost->cost_b);
	}
	else if (cost->cost_a < 0 && cost->cost_b < 0)
	{
		cost->use_rr = -1;
		cost->total = calculate_total_same_direction(cost->cost_a,
				cost->cost_b);
	}
	else
	{
		cost->use_rr = 0;
		cost->total = calculate_total_different_direction(cost->cost_a,
				cost->cost_b);
	}
}

t_cost	calculate_cost(t_stack *a, t_stack *b, int pos_in_b, int value)
{
	t_cost	cost;

	cost.cost_b = calculate_cost_b(pos_in_b, b->size);
	cost.cost_a = calculate_cost_a(a, value);
	set_cost_direction(&cost);
	return (cost);
}
