/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_a_and_b.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 17:20:41 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/27 17:24:06 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	push_non_lis_to_b(t_stack *a, t_stack *b, int *lis_mark)
{
	int	size;
	int	i;
	int	mid;

	size = a->size;
	i = 0;
	while (i < size)
	{
		mid = a->size / 2;
		if (!lis_mark[a->first->index])
		{
			pb(a, b);
			if (b->first->index < mid)
				rb(b);
		}
		else
			ra(a);
		i++;
	}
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
