#include "push_swap.h"

void	sort_radix(t_data *data)
{
	int	size;
	int	max_index;
	int	bits;
	int	bit;
	int	i;

	size = stack_size(data->stack_a);
	if (size < 2)
		return ;
	max_index = size - 1;
	bits = 0;
	while ((max_index >> bits) != 0)
		bits++;
	bit = 0;
	while (bit < bits)
	{
		i = 0;
		while (i < size)
		{
			if (((data->stack_a->index >> bit) & 1) == 0)
				pb(data);
			else
				ra(data);
			i++;
		}
		while (data->stack_b)
			pa(data);
		bit++;
	}
}
