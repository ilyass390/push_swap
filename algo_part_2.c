/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_part2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 16:33:51 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/24 16:33:57 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	calculate_lis_lengths(int *indices, int *lis_len, int *previous,
		int size)
{
	int	i;
	int	j;

	i = 0;
	while (i < size)
	{
		j = 0;
		while (j < i)
		{
			if (indices[j] < indices[i])
			{
				if (lis_len[j] + 1 > lis_len[i])
				{
					lis_len[i] = lis_len[j] + 1;
					previous[i] = j;
				}
			}
			j++;
		}
		i++;
	}
}

void	mark_lis_elements(int *lis_len, int *previous, int *in_lis, int size)
{
	int	max_pos;

	max_pos = get_max_index(lis_len, size);
	while (max_pos != -1)
	{
		in_lis[max_pos] = 1;
		max_pos = previous[max_pos];
	}
}

int	*calculate_lis_from_indices(int *indices, int size, int *lis_length)
{
	int	*lis_len;
	int	*previous;
	int	*in_lis;

	if (!alocate_arrays(size, &lis_len, &previous, &in_lis))
		return (NULL);
	initialize_lis_arrays(lis_len, previous, in_lis, size);
	calculate_lis_lengths(indices, lis_len, previous, size);
	mark_lis_elements(lis_len, previous, in_lis, size);
	*lis_length = lis_len[get_max_index(lis_len, size)];
	return (free(previous), free(lis_len), in_lis);
}

int	*create_rotated_view(int *indices, int size, int rotation)
{
	int	*rotated;
	int	i;

	rotated = malloc(sizeof(int) * size);
	i = 0;
	if (!rotated)
	{
		return (NULL);
	}
	while (i < size)
	{
		rotated[i] = indices[(i + rotation) % size];
		i++;
	}
	return (rotated);
}

int	find_index_zero_position(t_stack *stack)
{
	t_element	*tmp;
	int			pos;

	tmp = stack->first;
	pos = 0;
	while (tmp)
	{
		if (tmp->index == 0)
			return (pos);
		tmp = tmp->next;
		pos++;
	}
	return (0);
}
