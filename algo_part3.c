/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_part3.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 04:40:00 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/20 20:26:18 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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
    int		pos;
    int		min_diff;
    int		diff;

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
