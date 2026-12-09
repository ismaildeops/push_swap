#include "push_swap.h"

static int	position_of_min(t_node *stack)
{
	int	position;
	int	min_position;
	int	min_index;

	position = 0;
	min_position = 0;
	min_index = INT_MAX;
	while (stack)
	{
		if (stack->index < min_index)
		{
			min_index = stack->index;
			min_position = position;
		}
		position++;
		stack = stack->next;
	}
	return (min_position);
}

static void	bring_to_top(t_data *data, int position)
{
	int	size;

	size = stack_size(data->stack_a);
	if (position <= size / 2)
	{
		while (position-- > 0)
			ra(data);
	}
	else
	{
		while (position++ < size)
			rra(data);
	}
}

void	sort_simple(t_data *data)
{
	while (data->stack_a)
	{
		bring_to_top(data, position_of_min(data->stack_a));
		pb(data);
	}
	while (data->stack_b)
		pa(data);
}
