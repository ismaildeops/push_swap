#include "push_swap.h"

const char	*adaptive_strategy(int size, double disorder_value)
{
	(void)disorder_value;
	if (size <= 5)
		return ("small");
	return ("lis");
}

void	sort_adaptive(t_data *data, double disorder_value)
{
	const char	*strategy;

	strategy = adaptive_strategy(stack_size(data->stack_a), disorder_value);
	if (strategy[0] == 's')
		sort_small(data);
	else
		sort_lis(data);
}
