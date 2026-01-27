/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotations.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 20:05:26 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/27 17:37:37 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	*create_rotated_view(int *indices, int size, int rotation)
{
	int	*rotated;
	int	i;

	rotated = malloc(sizeof(int) * size);
	i = 0;
	if (!rotated)
		return (NULL);
	while (i < size)
	{
		rotated[i] = indices[(i + rotation) % size];
		i++;
	}
	return (rotated);
}

void	search_rotations(int *indices, int size, t_range range,
		t_rotation_data *data)
{
	int	rot;

	rot = range.start;
	while (rot <= range.end)
	{
		init_best_rotation(indices, size, rot, data);
		rot++;
	}
}

t_range	calculate_search_range(t_stack *stack)
{
	t_range	range;
	int		zero_pos;
	int		search_width;

	zero_pos = find_index_zero_position(stack);
	search_width = 10;
	range.start = zero_pos - search_width;
	if (range.start < 0)
		range.start = 0;
	range.end = zero_pos + search_width;
	if (range.end >= (int)stack->size)
		range.end = stack->size - 1;
	return (range);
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

void	init_best_rotation(int *indices, int size, int rot,
		t_rotation_data *data)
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

void	find_best_rotation(t_stack *stack, int *best_rot, int **best_in_lis,
		int *best_len)
{
	int				*indices;
	t_range			range;
	t_rotation_data	data;

	indices = init_rotation_search(stack, best_in_lis, best_rot, best_len);
	if (!indices)
		return ;
	data.best_len = *best_len;
	data.best_rot = *best_rot;
	data.best_in_lis = *best_in_lis;
	range = calculate_search_range(stack);
	search_rotations(indices, stack->size, range, &data);
	*best_len = data.best_len;
	*best_rot = data.best_rot;
	*best_in_lis = data.best_in_lis;
	free(indices);
}
