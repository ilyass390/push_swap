/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_part1.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 04:40:00 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/20 20:27:49 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	assign_indices(t_stack *stack)
{
    t_element	*elem;
    t_element	*tmp;
    int		i;
    int		count;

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
