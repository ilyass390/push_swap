/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_part7.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 16:38:42 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/24 16:39:07 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	find_cheapest_element(t_stack *a, t_stack *b, t_cost *cheapest_cost)
{
	t_element	*tmp;
	int			pos;
	t_cost		cost;
	int			cheapest_pos;

	tmp = b->first;
	pos = 0;
	cheapest_pos = 0;
	cheapest_cost->total = INT_MAX;
	while (tmp)
	{
		cost = calculate_cost(a, b, pos, tmp->value);
		if (cost.total < cheapest_cost->total
			|| (cost.total == cheapest_cost->total && cost.use_rr != 0
				&& cheapest_cost->use_rr == 0))
		{
			*cheapest_cost = cost;
			cheapest_pos = pos;
		}
		tmp = tmp->next;
		pos++;
	}
	return (cheapest_pos);
}

void	execute_rr(t_stack *a, t_stack *b, int *moves_a, int *moves_b)
{
	while (*moves_a > 0 && *moves_b > 0)
	{
		rr(a, b);
		(*moves_a)--;
		(*moves_b)--;
	}
}

void	execute_rrr(t_stack *a, t_stack *b, int *moves_a, int *moves_b)
{
	while (*moves_a < 0 && *moves_b < 0)
	{
		rrr(a, b);
		(*moves_a)++;
		(*moves_b)++;
	}
}

void	execute_remaining_a(t_stack *a, int moves_a)
{
	while (moves_a > 0)
	{
		ra(a);
		moves_a--;
	}
	while (moves_a < 0)
	{
		rra(a);
		moves_a++;
	}
}

void	execute_remaining_b(t_stack *b, int moves_b)
{
	while (moves_b > 0)
	{
		rb(b);
		moves_b--;
	}
	while (moves_b < 0)
	{
		rrb(b);
		moves_b++;
	}
}
