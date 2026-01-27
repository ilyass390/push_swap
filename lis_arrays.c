/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lis_arrays.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 20:03:16 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/26 20:04:31 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	*alocate_arrays(size_t size, int **lis_len, int **previous, int **in_lis)
{
	*lis_len = malloc(sizeof(int) * size);
	if (!*lis_len)
		return (NULL);
	*previous = malloc(sizeof(int) * size);
	if (!*previous)
		return (free(*lis_len), NULL);
	*in_lis = malloc(sizeof(int) * size);
	if (!*in_lis)
		return (free(*lis_len), free(*previous), NULL);
	return (*in_lis);
}

void	initialize_lis_arrays(int *lis_len, int *previous, int *in_lis,
		int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		lis_len[i] = 1;
		previous[i] = -1;
		in_lis[i] = 0;
		i++;
	}
}
