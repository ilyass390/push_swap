/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_functions.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/30 16:00:34 by iamessag          #+#    #+#             */
/*   Updated: 2025/12/30 16:19:35 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_stack	*create_stack()
{
	t_stack *stack;
	stack = malloc(sizeof(stack));
	if (!stack)
		return NULL;
	stack->first = NULL;
	stack->last = NULL;
	stack->size = 0;
	return (stack);
}

t_element	*create_element(int value)
{
	t_element	*element;

	element = malloc(sizeof(t_element));
	if(!element)
		return (NULL);
	element->index = -1;
	element->next = NULL;
	element->prev = NULL;
	element->value = value;
	return (element);
}


void	push_back(t_stack *stack, t_element *elem)
{
	if (!stack || !elem)
		return ;
	if (stack->size == 0)
	{
		stack->first = elem;
		stack->last = elem;
	}
	else
	{
		elem->prev = stack->last;
		stack->last->next = elem;
		stack->last = elem;
	}
	stack->size++;
}

void s(t_stack *stack) {
	if (!stack->first->next)
		return ;
	
	t_element *one = stack->first;
	t_element *two = stack->first->next; 

	one->next = two->next;
	one->prev = two;

	two->next = one;
	two->prev = NULL;

	stack->first = two;
}

void	push(t_stack *a, t_stack *b)
{
	t_element	*node;

	if (!b || b->size == 0)
		return ;

	node = b->first;

	b->first = node->next;
	if (b->first)
		b->first->prev = NULL;
	else
		b->last = NULL;
	b->size--;

	node->next = a->first;
	node->prev = NULL;
	if (a->first)
		a->first->prev = node;
	else
		a->last = node;
	a->first = node;
	a->size++;
}