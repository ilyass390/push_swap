#include "push_swap.h"
#include <stdio.h>
#include <stdlib.h>

int	main(int ac, char *av[])
{
	t_stack		*stack_a;
	t_element	*ele;

	stack_a = parse_and_fill_stack(ac, av);
	if (!stack_a)
		return (0);
	
	assign_indices(stack_a);
	ele = stack_a->first;
	printf("stack a: \n");
	while (ele)
	{
		printf("value : %d; index : %d\n", ele->value,ele->index);
		ele = ele->next;
	}
	
	return (0);
}
