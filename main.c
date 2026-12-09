#include "push_swap.h"
#include <stdio.h>

int	main(int ac, char **av)
{
	t_data	data;
	init_data(&data);
	data.stack_a = build_stack_a(av, ac);
	if (is_sorted(data.stack_a))
	{
		free_stack(&data.stack_a);
		return (0);
	}
	/* TODO (next step): dispatch to simple/medium/complex/adaptive strategy */
	free_stack(&data.stack_a);
	free_stack(&data.stack_b);
	return (0);
}