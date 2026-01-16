/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 18:17:20 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/16 18:05:33 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>
#include <stdlib.h>

int	main(int ac, char **av)
{
	t_stack	*stack_a;
	t_stack	*stack_b;
	int		lis_lengh;
	int		rotation_needed;
	int		*in_lis;
	int		original_size;
	int		i;
	int 	*lis_mark;

	

	stack_a = parse_and_fill_stack(ac, av);
	if (!stack_a)
		return (0);
	assign_indices(stack_a);
	if (is_sorted(stack_a))
		return (0);

	if (stack_a->size == 2)
		return (sort_2(stack_a), 0);

	if (stack_a->size == 3)
		return (sort_3(stack_a), 0);

	if (stack_a->size == 5)
	{
		stack_b = create_stack();
		sort_5(stack_a, stack_b);
		return (0);
	}
	original_size = stack_a->size;
	in_lis = get_circular_lis(stack_a, &lis_lengh, &rotation_needed);
	i = 0;
	if (rotation_needed <= (int)stack_a->size / 2)
	{
		while (rotation_needed--)
			ra(stack_a);
	}
	else
	{
		rotation_needed = stack_a->size - rotation_needed;
		while (rotation_needed--)
			rra(stack_a);
	}
	lis_mark = build_lis_mark(stack_a, in_lis);
	free(in_lis);
	stack_b = create_stack();
	push_non_lis_to_b(stack_a, stack_b, lis_mark);
	free(lis_mark);
	push_all_back_to_a(stack_a, stack_b);
	rotate_to_min(stack_a);

	return (0);
}
