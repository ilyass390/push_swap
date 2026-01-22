/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 10:46:40 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/22 16:10:16 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	assign_indices(t_stack *stack)
{
	t_element	*elem;
	t_element	*tmp;
	int			i;
	int			count;

	count = 0;
	i = 0;
	elem = stack->first;
	while (i < (int)stack->size)
	{
		tmp = stack->first;
		count = 0;
		while (tmp)
		{
			if (elem->value > tmp->value)
				count++;
			tmp = tmp->next;
		}
		elem->index = count;
		elem = elem->next;
		i++;
	}
}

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
void	initialize_lis_arrays(int *lis_len, int *previous, int *in_lis, int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		lis_len[i] = 1;
		previous[i] = -1;
		in_lis[i] = 0;
		i++;
	}
}

int	*extract_indices(t_stack *stack)
{
	int			*indices;
	t_element	*tmp;
	int			i;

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

void	calculate_lis_lengths(int *indices, int *lis_len, int *previous, int size)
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

void	search_rotations(int *indices, int size, int start, int end, t_rotation_data *data)
{
	int	rot;

	rot = start;
	while (rot <= end)
	{
		try_one_rotation(indices, size, rot, data);
		rot++;
	}
}
void	find_best_rotation(t_stack *stack, int *best_rot, int **best_in_lis, int *best_len)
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

int	*init_rotation_search(t_stack *stack, int **best_in_lis, int *best_rot, int *best_len)
{
	int	*indices;

	indices = extract_indices(stack);
	if (!indices)
		return (NULL);
	*best_len = try_rotation(indices, stack->size, 0, best_in_lis);
	*best_rot = 0;
	return (indices);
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

int	find_target_position(t_stack *a, int value)
{
	t_element	*tmp;
	t_element	*target;
	int			pos;
	int			min_diff;
	int			diff;

	tmp = a->first;
	target = NULL;
	min_diff = INT_MAX;
	while (tmp)
	{
		if (tmp->value > value)
		{
			diff = tmp->value - value;
			if (diff < min_diff)
			{
				min_diff = diff;
				target = tmp;
			}
		}
		tmp = tmp->next;
	}
	if (!target)
	{
		tmp = a->first;
		target = tmp;
		while (tmp)
		{
			if (tmp->value < target->value)
				target = tmp;
			tmp = tmp->next;
		}
	}
	tmp = a->first;
	pos = 0;
	while (tmp)
	{
		if (tmp == target)
			return (pos);
		tmp = tmp->next;
		pos++;
	}
	return (0);
}

t_cost	calculate_cost(t_stack *a, t_stack *b, int pos_in_b, int value)
{
	t_cost	cost;
	int		target_pos;
	int		size_a;
	int		size_b;
	int		abs_a;
	int		abs_b;

	size_a = a->size;
	size_b = b->size;
	if (pos_in_b <= size_b / 2)
		cost.cost_b = pos_in_b;
	else
		cost.cost_b = -(size_b - pos_in_b);
	target_pos = find_target_position(a, value);
	if (target_pos <= size_a / 2)
		cost.cost_a = target_pos;
	else
		cost.cost_a = -(size_a - target_pos);
	if (cost.cost_a >= 0 && cost.cost_b >= 0)
	{
		cost.use_rr = 1;
		cost.total = (cost.cost_a > cost.cost_b) ? cost.cost_a : cost.cost_b;
	}
	else if (cost.cost_a < 0 && cost.cost_b < 0)
	{
		cost.use_rr = -1;
		abs_a = -cost.cost_a;
		abs_b = -cost.cost_b;
		cost.total = (abs_a > abs_b) ? abs_a : abs_b;
	}
	else
	{
		cost.use_rr = 0;
		abs_a = (cost.cost_a < 0) ? -cost.cost_a : cost.cost_a;
		abs_b = (cost.cost_b < 0) ? -cost.cost_b : cost.cost_b;
		cost.total = abs_a + abs_b;
	}
	return (cost);
}

int	find_cheapest_element(t_stack *a, t_stack *b, t_cost *cheapest_cost)
{
	t_element	*tmp;
	int			pos;
	t_cost		cost;
	int			cheapest_pos;

	tmp = b->first;
	pos = 0;
	cheapest_pos = 0;
	cheapest_cost->total = INT_MAX;
	while (tmp)
	{
		cost = calculate_cost(a, b, pos, tmp->value);
		if (cost.total < cheapest_cost->total
			|| (cost.total == cheapest_cost->total && cost.use_rr != 0
				&& cheapest_cost->use_rr == 0))
		{
			*cheapest_cost = cost;
			cheapest_pos = pos;
		}
		tmp = tmp->next;
		pos++;
	}
	return (cheapest_pos);
}

void	execute_move(t_stack *a, t_stack *b, t_cost cost)
{
	int	moves_a;
	int	moves_b;

	moves_a = cost.cost_a;
	moves_b = cost.cost_b;
	if (cost.use_rr == 1)
	{
		while (moves_a > 0 && moves_b > 0)
		{
			rr(a, b);
			moves_a--;
			moves_b--;
		}
	}
	else if (cost.use_rr == -1)
	{
		while (moves_a < 0 && moves_b < 0)
		{
			rrr(a, b);
			moves_a++;
			moves_b++;
		}
	}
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

void	rotate_to_min(t_stack *a)
{
	t_element	*tmp;
	t_element	*min;
	int			pos;
	int			min_pos;
	int			i;

	if (!a || a->size == 0)
		return ;
	tmp = a->first;
	min = tmp;
	min_pos = 0;
	pos = 0;
	while (tmp)
	{
		if (tmp->value < min->value)
		{
			min = tmp;
			min_pos = pos;
		}
		tmp = tmp->next;
		pos++;
	}
	if (min_pos <= (int)a->size / 2)
	{
		i = 0;
		while (i < min_pos)
		{
			ra(a);
			i++;
		}
	}
	else
	{
		i = min_pos;
		while (i < (int)a->size)
		{
			rra(a);
			i++;
		}
	}
}
int	is_sorted(t_stack *a)
{
	t_element	*tmp;
	
	tmp = a->first;
	while (tmp && tmp->next)
	{
		if (tmp->index > tmp->next->index)
			return (0);
		tmp = tmp->next;
	}
	return (1);
}

void	sort_2(t_stack *a)
{
	if (a->first->index > a->first->next->index)
		sa(a);
}
void	sort_3(t_stack *a)
{
	int	x;
	int	y;
	int	z;
	x = a->first->index;
	y = a->first->next->index;
	z = a->last->index;
	if (x > y && y < z && x < z)
		sa(a);
	else if (x > y && y > z)
	{
		sa(a);
		rra(a);
	}
	else if (x > y && y < z && x > z)
		ra(a);
	else if (x < y && y > z && x < z)
	{
		sa(a);
		ra(a);
	}
	else if (x < y && y > z && x > z)
		rra(a);
}

int	get_min_pos(t_stack *a)
{
	t_element	*tmp;
	int			pos;
	int			min_pos;
	int			min_index;

	tmp = a->first;
	min_index = tmp->index;
	min_pos = 0;
	pos = 0;
	while (tmp)
	{
		if (tmp->index < min_index)
		{
			min_index = tmp->index;
			min_pos = pos;
		}
		tmp = tmp->next;
		pos++;
	}
	return (min_pos);
}

void push_min_to_b(t_stack *a, t_stack *b)
{
    int min_pos;
    int rotations;

    min_pos = get_min_pos(a);
    if (min_pos <= (int)a->size / 2)
    {
        rotations = min_pos;
        while (rotations--)
            ra(a);
    }
    else
    {
        rotations = (int)a->size - min_pos;
        while (rotations--)
            rra(a);
    }
    pb(a, b);
}

void	sort_5(t_stack *a, t_stack *b)
{
	push_min_to_b(a, b);
	push_min_to_b(a, b);
	sort_3(a);
	pa(a, b);
	pa(a, b);
}
