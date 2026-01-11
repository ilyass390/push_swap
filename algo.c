/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iamessag <iamessag@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 10:46:40 by iamessag          #+#    #+#             */
/*   Updated: 2026/01/11 02:24:51 by iamessag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void assign_indices(t_stack *stack)
{
	t_element *elem;
	t_element *tmp;
	int i;
	int count;

	count = 0;
	i = 0;
	elem = stack->first;
	while (i < (int)stack->size)
	{
		tmp = stack->first;
		count = 0;
		while (tmp)
		{
			if(elem->value > tmp->value)
				count++;
			tmp = tmp->next;
		}
		elem->index = count;
		elem = elem->next;
		i++;
	}
}

int *alocate_arrays(size_t size, int **lis_len, int **previous, int **in_lis, int **indices)
{
	*lis_len = malloc(sizeof(int) * size);
	if(!*lis_len)
		return(NULL);
	*previous = malloc(sizeof(int) * size);
	if(!*previous)
		return(free(*lis_len), NULL);
	*in_lis = malloc(sizeof(int) * size);
	if(!*in_lis)
		return(free(*lis_len), free(*previous), NULL);
	*indices = malloc(sizeof(int) * size);
	if(!*indices)
		return(free(*lis_len), free(*previous), free(*in_lis), NULL);
	return *in_lis;
}

int get_max_index(int *lis_len, int size)
{
    int i = 0;
    int max_index = 0;
    int max_value = lis_len[0];

    while (i < size)
    {
        if(lis_len[i] > max_value)
        {
            max_value = lis_len[i];
            max_index = i;
        }
        i++;
    }
    return (max_index);
}

int *calculate_lis(t_stack *stack, int *lis_lengh)
{
	int *lis_len;
	int *previous;
	int *in_lis;
	int *indices;
	t_element *tmp;
	int i;
	int j;
	
	if(!alocate_arrays(stack->size, &lis_len, &previous, &in_lis, &indices))
		return (NULL);
	i = 0;
	tmp = stack->first;
	while (i < (int)stack->size)
	{
		lis_len[i] = 1;
		previous[i] = -1;
		in_lis[i] = 0;
		indices[i++] = tmp->index;
		tmp = tmp->next;
	}
	i = 0;
	while(i < (int)stack->size)
	{
		j = 0;
		while (j < i)
		{
			if(indices[j] < indices[i])
			{	
				if(lis_len[j] + 1 > lis_len[i])
				{
					lis_len[i] = lis_len[j] + 1;
					previous[i] = j;
				}
			}
			j++;
		}
		i++;	
	}
	i = get_max_index(lis_len, (int)stack->size);
	while(i != -1)
	{
		in_lis[i] = 1;
		i = previous[i];
	}
	*lis_lengh = lis_len[get_max_index(lis_len, (int)stack->size)];
	return (free(previous), free(indices), free(lis_len), in_lis);
}

