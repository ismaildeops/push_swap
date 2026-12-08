#include "push_swap.h"

int	main(int ac, char **av)
{
	t_data	data;

	init_data(&data);
	data.a = build_stack_a(av, ac);
	if (is_sorted(data.a))
	{
		free_stack(&data.a);
		return (0);
	}
	/* TODO (next step): dispatch to simple/medium/complex/adaptive strategy */
	free_stack(&data.a);
	free_stack(&data.b);
	return (0);
}