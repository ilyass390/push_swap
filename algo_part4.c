/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_part4.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 04:40:00 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/20 19:41:22 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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
