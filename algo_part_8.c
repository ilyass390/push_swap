/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_part_8.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 16:40:44 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/24 16:51:02 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	execute_move(t_stack *a, t_stack *b, t_cost cost)
{
	int	moves_a;
	int	moves_b;

	moves_a = cost.cost_a;
	moves_b = cost.cost_b;
	if (cost.use_rr == 1)
		execute_rr(a, b, &moves_a, &moves_b);
	else if (cost.use_rr == -1)
		execute_rrr(a, b, &moves_a, &moves_b);
	execute_remaining_a(a, moves_a);
	execute_remaining_b(b, moves_b);
	pa(a, b);
}

void	push_all_back_to_a(t_stack *a, t_stack *b)
{
	t_cost	cheapest;

	while (b->size > 0)
	{
		find_cheapest_element(a, b, &cheapest);
		execute_move(a, b, cheapest);
	}
}
