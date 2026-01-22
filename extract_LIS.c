/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   extract_LIS.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 21:00:00 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/22 16:00:51 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	*alocate_arrays(size_t size, int **lis_len, int **previous, int **in_lis)
{
    *lis_len = malloc(sizeof(int) * size);
    if (!*lis_len)
        return (NULL);
    *previous = malloc(sizeof(int) * size);
    if (!*previous)
        return (free(*lis_len), NULL);
    *in_lis = malloc(sizeof(int) * size);
    if (!*in_lis)
        return (free(*lis_len), free(*previous), NULL);
    return (*in_lis);
}

int	get_max_index(int *lis_len, int size)
{
    int	i;
    int	max_index;
    int	max_value;

    i = 0;
    max_index = 0;
    max_value = lis_len[0];
    while (i < size)
    {
        if (lis_len[i] > max_value)
        {
            max_value = lis_len[i];
            max_index = i;
        }
        i++;
    }
    return (max_index);
}

int	*calculate_lis_from_indices(int *indices, int size, int *lis_length)
{
    int	*lis_len;
    int	*previous;
    int	*in_lis;
    int	i;
    int	j;

    if (!alocate_arrays(size, &lis_len, &previous, &in_lis))
        return (NULL);
    i = 0;
    while (i < size)
    {
        lis_len[i] = 1;
        previous[i] = -1;
        in_lis[i] = 0;
        i++;
    }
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
    i = get_max_index(lis_len, size);
    while (i != -1)
    {
        in_lis[i] = 1;
        i = previous[i];
    }
    *lis_length = lis_len[get_max_index(lis_len, size)];
    return (free(previous), free(lis_len), in_lis);
}

int	*extract_indices(t_stack *stack)
{
    int		*indices;
    t_element	*tmp;
    int		i;

    indices = malloc(sizeof(int) * stack->size);
    if (!indices)
        return (NULL);
    i = 0;
    tmp = stack->first;
    while (i < (int)stack->size)
    {
        indices[i] = tmp->index;
        tmp = tmp->next;
        i++;
    }
    return (indices);
}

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

int	find_index_zero_position(t_stack *stack)
{
    t_element	*tmp;
    int		pos;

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

    *out_in_lis = NULL;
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
    *best_in_lis = NULL;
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
            if (*best_in_lis)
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

int	*build_lis_mark(t_stack *a, int *in_lis)
{
    int		*lis_mark;
    t_element	*tmp;
    int		i;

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
