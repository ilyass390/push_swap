/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_functions_2.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 17:49:07 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/24 17:19:07 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	rotate(t_stack *stack)
{
	t_element	*first;
	t_element	*second;

	if (!stack || !stack->first || stack->size < 2)
		return ;
	first = stack->first;
	second = stack->first->next;
	second->prev = NULL;
	first->next = NULL;
	first->prev = stack->last;
	stack->last->next = first;
	stack->last = first;
	stack->first = second;
}

void	reverse_rotate(t_stack *stack)
{
	t_element	*last;
	t_element	*second_to_last;

	if (!stack || !stack->first || stack->size < 2)
		return ;
	last = stack->last;
	second_to_last = stack->last->prev;
	second_to_last->next = NULL;
	last->prev = NULL;
	last->next = stack->first;
	stack->first->prev = last;
	stack->first = last;
	stack->last = second_to_last;
}
