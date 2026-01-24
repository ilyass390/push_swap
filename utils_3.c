/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_3.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 17:16:44 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/24 17:16:50 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	error_exit(void)
{
	write(2, "Error\n", 6);
	exit(-1);
}

void	free_split(char **split)
{
	int	i;

	i = 0;
	while (split[i])
		free(split[i++]);
	free(split);
}

void	free_stacks(t_stack *stack)
{
	t_element	*ele;
	t_element	*tmp;

	ele = stack->first;
	while (ele)
	{
		tmp = ele->next;
		free(ele);
		ele = tmp;
	}
	free(stack);
}
