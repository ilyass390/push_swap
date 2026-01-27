/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_chepest_element.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 17:30:43 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/27 17:31:12 by iamessag         ###   ########.fr       */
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
