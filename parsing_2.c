/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 17:50:54 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/17 17:51:31 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	process_argument(t_stack *stack, char *arg)
{
	char	**split_args;
	int		k;

	split_args = ft_split(arg, ' ');
	if (!split_args)
		error_exit();
	k = 0;
	while (split_args[k])
	{
		process_number(stack, split_args[k], split_args);
		k++;
	}
	free_split(split_args);
}

t_stack	*parse_and_fill_stack(int ac, char **av)
{
	t_stack	*stack;
	int		i;

	if (ac < 2)
		return (NULL);
	if (!is_valid(ac, av))
		error_exit();
	stack = create_stack();
	if (!stack)
		error_exit();
	i = 1;
	while (i < ac)
	{
		process_argument(stack, av[i]);
		i++;
	}
	return (stack);
}
