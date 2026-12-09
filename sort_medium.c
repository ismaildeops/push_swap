#include "push_swap.h"

void	sort_medium(t_data *data)
{
	if (stack_size(data->stack_a) <= 5)
		sort_small(data);
	else
		sort_lis(data);
}
