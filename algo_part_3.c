/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_part3.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 16:35:15 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/24 16:35:21 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	try_rotation(int *indices, int size, int rotation, int **out_in_lis)
{
	int	*rotated_indices;
	int	*in_lis;
	int	lis_len;

	rotated_indices = create_rotated_view(indices, size, rotation);
	if (!rotated_indices)
		return (0);
	in_lis = calculate_lis_from_indices(rotated_indices, size, &lis_len);
	free(rotated_indices);
	if (!in_lis)
		return (0);
	*out_in_lis = in_lis;
	return (lis_len);
}

void	calculate_search_range(t_stack *stack, int *start, int *end)
{
	int	zero_pos;
	int	range;

	zero_pos = find_index_zero_position(stack);
	range = 10;
	*start = zero_pos - range;
	if (*start < 0)
		*start = 0;
	*end = zero_pos + range;
	if (*end >= (int)stack->size)
		*end = stack->size - 1;
}

void	try_one_rotation(int *indices, int size, int rot, t_rotation_data *data)
{
	int	*in_lis;
	int	lis_len;

	if (rot == 0)
		return ;
	lis_len = try_rotation(indices, size, rot, &in_lis);
	if (lis_len > data->best_len)
	{
		data->best_len = lis_len;
		data->best_rot = rot;
		free(data->best_in_lis);
		data->best_in_lis = in_lis;
	}
	else
		free(in_lis);
}

void	search_rotations(int *indices, int size, int start, int end,
		t_rotation_data *data)
{
	int	rot;

	rot = start;
	while (rot <= end)
	{
		try_one_rotation(indices, size, rot, data);
		rot++;
	}
}

int	*init_rotation_search(t_stack *stack, int **best_in_lis, int *best_rot,
		int *best_len)
{
	int	*indices;

	indices = extract_indices(stack);
	if (!indices)
		return (NULL);
	*best_len = try_rotation(indices, stack->size, 0, best_in_lis);
	*best_rot = 0;
	return (indices);
}
