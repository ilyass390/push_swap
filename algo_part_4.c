/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_part_4.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 16:35:54 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/24 16:36:33 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	find_best_rotation(t_stack *stack, int *best_rot, int **best_in_lis,
		int *best_len)
{
	int				*indices;
	int				start;
	int				end;
	t_rotation_data	data;

	indices = init_rotation_search(stack, best_in_lis, best_rot, best_len);
	if (!indices)
		return ;
	data.best_len = *best_len;
	data.best_rot = *best_rot;
	data.best_in_lis = *best_in_lis;
	calculate_search_range(stack, &start, &end);
	search_rotations(indices, stack->size, start, end, &data);
	*best_len = data.best_len;
	*best_rot = data.best_rot;
	*best_in_lis = data.best_in_lis;
	free(indices);
}

int	*get_circular_lis(t_stack *stack, int *lis_length, int *rotation_needed)
{
	int	*in_lis;
	int	best_rotation;
	int	best_len;

	find_best_rotation(stack, &best_rotation, &in_lis, &best_len);
	*lis_length = best_len;
	*rotation_needed = best_rotation;
	return (in_lis);
}

int	*build_lis_mark(t_stack *a, int *in_lis)
{
	int			*lis_mark;
	t_element	*tmp;
	int			i;

	lis_mark = malloc(sizeof(int) * a->size);
	if (!lis_mark)
		return (NULL);
	i = 0;
	while (i < (int)a->size)
		lis_mark[i++] = 0;
	tmp = a->first;
	i = 0;
	while (tmp)
	{
		if (in_lis[i])
			lis_mark[tmp->index] = 1;
		tmp = tmp->next;
		i++;
	}
	return (lis_mark);
}

void	push_non_lis_to_b(t_stack *a, t_stack *b, int *lis_mark)
{
	int	size;
	int	pushed;
	int	mid;

	size = a->size;
	pushed = 0;
	while (pushed < size)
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
		pushed++;
	}
}
