/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_lis_mark.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 17:19:43 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/27 17:20:13 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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
