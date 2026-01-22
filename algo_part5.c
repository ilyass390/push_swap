/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_part5.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 04:40:00 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/20 19:41:22 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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

void	push_min_to_b(t_stack *a, t_stack *b)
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
