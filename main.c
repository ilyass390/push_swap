#include <stdio.h>
#include  <stdlib.h>
#include "push_swap.h"
#include <stdlib.h>


int is_empty(char *str)
{
    int i = 0;
    
    if (!str || str[0] == '\0')
        return 1;
    while (str[i])
    {
        if (str[i] != ' ')
            return 0;
        i++;
    }
    return 1;
}

int is_valid_string(char *str)
{
    int i = 0;
    
    while (str[i])
    {
        while (str[i] == ' ')
            i++;
        if (str[i] == '\0')
            break;
        if (str[i] == '-' || str[i] == '+')
            i++;
        if (!ft_isdigit(str[i]))
            return 0;
        while (ft_isdigit(str[i]))
            i++;
        if (str[i] != ' ' && str[i] != '\0')
            return 0;
    }
    return 1;
}

int is_valide(int ac, char *av[])
{
    int j = 1;
    
    while (j < ac)
    {
        if (is_empty(av[j]))
            return 0;
        if (!is_valid_string(av[j]))
            return 0;
        j++;
    }
    return 1;
}

int	main(int ac, char *av[])
{
	if(ac < 2)
		return (0);
	
	if(is_valide(ac, av))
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
