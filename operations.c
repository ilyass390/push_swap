/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/01 16:48:10 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/01 20:59:10 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <push_swap.h>

void sa(t_stack *a)
{
    s(a);
    write(1, "sa\n", 3);
}

void sb(t_stack *b)
{
    s(b);
    write(1, "sb\n", 3);
}

void ss(t_stack *a, t_stack *b)
{
    s(a);
    s(b);
    write(1, "ss\n", 3);
}


void pa(t_stack *a, t_stack *b)
{
    push(a, b);
    write(1, "pa\n", 3);
}

void pb(t_stack *a, t_stack *b)
{
    push(b, a);
    write(1, "pb\n", 3);
}


void ra(t_stack *a)
{
    rotate(a);
    write(1, "ra\n", 3);
}

void rb(t_stack *b)
{
    rotate(b);
    write(1, "rb\n", 3);
}

void rr(t_stack *a, t_stack *b)
{
    rotate(a);
    rotate(b);
    write(1, "rr\n", 3);
}

void rra(t_stack *a)
{
    reverse_rotate(a);
    write(1, "rra\n", 4);
}

void rrb(t_stack *b)
{
    reverse_rotate(b);
    write(1, "rrb\n", 4);
}

void rrr(t_stack *a, t_stack *b)
{
    reverse_rotate(a);
    reverse_rotate(b);
    write(1, "rrr\n", 4);
}
