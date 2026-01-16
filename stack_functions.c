/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_functions.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/30 16:00:34 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/13 18:21:37 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_stack	*create_stack(void)
{
	t_stack	*stack;

	stack = malloc(sizeof(t_stack));
	if (!stack)
		return (NULL);
	stack->first = NULL;
	stack->last = NULL;
	stack->size = 0;
	return (stack);
}

t_element	*create_element(int value)
{
	t_element	*element;

	element = malloc(sizeof(t_element));
	if (!element)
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

void	s(t_stack *stack)
{
	t_element	*one;
	t_element	*two;

	if (!stack || !stack->first || !stack->first->next)
		return ;
	one = stack->first;
	two = stack->first->next;
	one->next = two->next;
	one->prev = two;
	two->next = one;
	two->prev = NULL;
	if (one->next)
		one->next->prev = one;
	else
		stack->last = one;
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
