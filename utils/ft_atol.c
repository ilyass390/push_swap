/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atol.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/30 17:39:07 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/05 22:08:12 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int	ft_atol(const char *str, long *res)
{
	int	sign;
	int	i;

	i = 0;
	*res = 0;
	sign = 1;
	while (ft_isspace(str[i]))
		i++;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		*res = (*res * 10) + (str[i] - '0');
		if ((*res > 2147483648) || (*res == 2147483648 && sign == 1))
			return (0);
		i++;
	}
	*res = *res * sign;
	return (1);
}

