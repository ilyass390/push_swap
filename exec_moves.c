/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_moves.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 16:38:42 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/27 17:31:59 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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
