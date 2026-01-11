/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 22:44:40 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/08 23:25:12 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_empty(char *str)
{
	int	i;

	i = 0;
	if (!str || str[0] == '\0')
		return (1);
	while (str[i])
	{
		if (str[i] != ' ')
			return (0);
		i++;
	}
	return (1);
}

int	is_valid_string(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		while (str[i] == ' ')
			i++;
		if (str[i] == '\0')
			break ;
		if (str[i] == '-' || str[i] == '+')
			i++;
		if (!ft_isdigit(str[i]))
			return (0);
		while (ft_isdigit(str[i]))
			i++;
		if (str[i] != ' ' && str[i] != '\0')
			return (0);
	}
	return (1);
}

int	is_valid(int ac, char *av[])
{
	int	j;

	j = 1;
	while (j < ac)
	{
		if (is_empty(av[j]))
			return (0);
		if (!is_valid_string(av[j]))
			return (0);
		j++;
	}
	return (1);
}

int	check_duplicate(t_stack *stack, long value)
{
	t_element	*tmp;
	int			j;

	tmp = stack->first;
	j = 0;
	while (j < (int)stack->size)
	{
		if (value == tmp->value)
			return (1);
		tmp = tmp->next;
		j++;
	}
	return (0);
}

void	process_number(t_stack *stack, char *str, char **split)
{
	long	res;

	if (!ft_atol(str, &res))
	{
		free_split(split);
		error_exit();
	}
	if (check_duplicate(stack, res))
	{
		free_split(split);
		error_exit();
	}
	push_back(stack, create_element((int)res));
}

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
