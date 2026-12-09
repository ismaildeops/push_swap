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

static void	sort_three(t_data *data)
{
	int	a;
	int	b;
	int	c;

	a = data->stack_a->index;
	b = data->stack_a->next->index;
	c = data->stack_a->next->next->index;
	if (a > b && a > c)
		ra(data);
	else if (b > a && b > c)
		rra(data);
	if (data->stack_a->index > data->stack_a->next->index)
		sa(data);
}

void	sort_small(t_data *data)
{
	if (stack_size(data->stack_a) == 2
		&& data->stack_a->index > data->stack_a->next->index)
		sa(data);
	while (stack_size(data->stack_a) > 3)
	{
		bring_to_top(data, position_of_min(data->stack_a));
		pb(data);
	}
	if (stack_size(data->stack_a) == 3)
		sort_three(data);
	while (data->stack_b)
		pa(data);
}
