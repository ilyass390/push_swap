#include <stdio.h>
#include  <stdlib.h>
#include "push_swap.h"
#include <stdlib.h>

int is_valide(char *av[])
{
	int i;

	i = 0;
	while (av[1][i])
	{	
		while(av[1][i] == ' ' && av[1][i])
			i++;
		if((av[1][i] == '-' || av[1][i] == '+'))
			i++;
		if(!ft_isdigit(av[1][i]) || av[1][i] != '\0')
			return 0;
		while (ft_isdigit(av[1][i]) )
			i++;
		if(av[1][i] != ' ' && av[1][i] != '\0')
			return 0;
	}
	return 1;
}

int	main(int ac, char *av[])
{
	if(ac < 2)
		return (0);
	
	if(is_valide(av))
		printf("valide");
	else
		printf("not valide");


	// t_stack *stack_a = create_stack();
	// t_stack *stack_b = create_stack();

	// // parsing retur true if kolchi correct otherwise false exit(1);
	// // split srtings of ac, exit program if av[x] != isnubmer, chexk for signs

	// int x = 0;
	// while (++x < ac)
	// 	push_back(stack_a, create_element(atoi(av[x])));
	
	// // ------------ print stack
	// // s(stack_a);
	// t_element *ele;
	// ele = stack_a->first;

	// printf("stack a: \t");
	// while (ele)
	// {
	// 	printf("%d\t", ele->value);
	// 	ele = ele->next;
	// }
	// push(stack_b, stack_a);
	// ele = stack_a->first;
	// printf("\nstack_a after: \t");
	// while (ele)
	// {
	// 	printf("%d\t", ele->value);
	// 	ele = ele->next;
	// }
	// ele = stack_b->first;
	// printf("\nstack_b after: \t");
	// while (ele)
	// {
	// 	printf("%d\t", ele->value);
	// 	ele = ele->next;
	// }

	return 0;
}
