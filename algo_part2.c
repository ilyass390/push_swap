/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_part2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 04:40:00 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/20 19:41:24 by iamessag         ###   ########.fr       */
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

void	find_best_rotation(t_stack *stack, int *best_rot, int **best_in_lis,
        int *best_len)
{
    int	*indices;
    int	zero_pos;
    int	range;
    int	start;
    int	end;
    int	rot;
    int	*in_lis;
    int	lis_len;

    indices = extract_indices(stack);
    if (!indices)
        return ;
    *best_len = try_rotation(indices, stack->size, 0, best_in_lis);
    *best_rot = 0;
    zero_pos = find_index_zero_position(stack);
    range = 10;
    start = zero_pos - range;
    if (start < 0)
        start = 0;
    end = zero_pos + range;
    if (end >= (int)stack->size)
        end = stack->size - 1;
    rot = start;
    while (rot <= end)
    {
        if (rot == 0)
        {
            rot++;
            continue ;
        }
        lis_len = try_rotation(indices, stack->size, rot, &in_lis);
        if (lis_len > *best_len)
        {
            *best_len = lis_len;
            *best_rot = rot;
            free(*best_in_lis);
            *best_in_lis = in_lis;
        }
        else
            free(in_lis);
        rot++;
    }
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
