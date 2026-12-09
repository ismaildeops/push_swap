#include "push_swap.h"

static int	rotation_cost(int position, int size)
{
	if (position <= size / 2)
		return (position);
	return (position - size);
}

static void	rotate_a(t_data *data, int rotations)
{
	while (rotations > 0)
	{
		ra(data);
		rotations--;
	}
	while (rotations < 0)
	{
		rra(data);
		rotations++;
	}
}

static void	rotate_b(t_data *data, int rotations)
{
	while (rotations > 0)
	{
		rb(data);
		rotations--;
	}
	while (rotations < 0)
	{
		rrb(data);
		rotations++;
	}
}

static int	successor_position(t_node *stack, int index)
{
	int	position;
	int	best_position;
	int	best_index;
	int	min_position;
	int	min_index;

	position = 0;
	best_position = -1;
	best_index = INT_MAX;
	min_position = 0;
	min_index = INT_MAX;
	while (stack)
	{
		if (stack->index < min_index)
		{
			min_index = stack->index;
			min_position = position;
		}
		if (stack->index > index && stack->index < best_index)
		{
			best_index = stack->index;
			best_position = position;
		}
		position++;
		stack = stack->next;
	}
	if (best_position == -1)
		return (min_position);
	return (best_position);
}

static int	rotation_count(int first, int second)
{
	int	first_abs;
	int	second_abs;

	first_abs = first;
	if (first_abs < 0)
		first_abs = -first_abs;
	second_abs = second;
	if (second_abs < 0)
		second_abs = -second_abs;
	if ((first >= 0 && second >= 0) || (first <= 0 && second <= 0))
	{
		if (first_abs > second_abs)
			return (first_abs);
		return (second_abs);
	}
	return (first_abs + second_abs);
}

static void	find_cheapest(t_data *data, int *best_a, int *best_b)
{
	t_node	*node;
	int		b_position;
	int		a_position;
	int		a_cost;
	int		b_cost;
	int		cost;
	int		best_cost;
	int		size_a;
	int		size_b;

	size_a = stack_size(data->stack_a);
	size_b = stack_size(data->stack_b);
	best_cost = INT_MAX;
	b_position = 0;
	node = data->stack_b;
	while (node)
	{
		a_position = successor_position(data->stack_a, node->index);
		a_cost = rotation_cost(a_position, size_a);
		b_cost = rotation_cost(b_position, size_b);
		cost = rotation_count(a_cost, b_cost);
		if (cost < best_cost)
		{
			best_cost = cost;
			*best_a = a_cost;
			*best_b = b_cost;
		}
		b_position++;
		node = node->next;
	}
}

static void	push_cheapest(t_data *data)
{
	int	cost_a;
	int	cost_b;

	cost_a = 0;
	cost_b = 0;
	find_cheapest(data, &cost_a, &cost_b);
	while (cost_a > 0 && cost_b > 0)
	{
		rr(data);
		cost_a--;
		cost_b--;
	}
	while (cost_a < 0 && cost_b < 0)
	{
		rrr(data);
		cost_a++;
		cost_b++;
	}
	rotate_a(data, cost_a);
	rotate_b(data, cost_b);
	pa(data);
}

static void	push_non_lis(t_data *data, int *keep, int size)
{
	int	remaining;

	remaining = size;
	while (remaining > 0)
	{
		if (keep[data->stack_a->index])
			ra(data);
		else
			pb(data);
		remaining--;
	}
}

static void	move_lis_to_flags(t_node *stack, int size, int *indices,
		int *keep, int *length, int *previous)
{
	int	best_position;
	int	i;
	int	j;

	i = 0;
	while (stack)
	{
		indices[i] = stack->index;
		stack = stack->next;
		i++;
	}
	i = 0;
	best_position = 0;
	while (i < size)
	{
		length[i] = 1;
		previous[i] = -1;
		j = 0;
		while (j < i)
		{
			if (indices[j] < indices[i] && length[j] + 1 > length[i])
			{
				length[i] = length[j] + 1;
				previous[i] = j;
			}
			j++;
		}
		if (length[i] > length[best_position])
			best_position = i;
		i++;
	}
	while (best_position >= 0)
	{
		keep[indices[best_position]] = 1;
		best_position = previous[best_position];
	}
}

static void	rotate_min_to_top(t_data *data)
{
	t_node	*node;
	int		position;
	int		min_position;
	int		min_index;

	position = 0;
	min_position = 0;
	min_index = INT_MAX;
	node = data->stack_a;
	while (node)
	{
		if (node->index < min_index)
		{
			min_index = node->index;
			min_position = position;
		}
		position++;
		node = node->next;
	}
	rotate_a(data, rotation_cost(min_position, stack_size(data->stack_a)));
}

static int	allocate_arrays(int size, int **indices, int **length,
		int **previous, int **keep)
{
	*indices = malloc(sizeof(int) * size);
	*length = malloc(sizeof(int) * size);
	*previous = malloc(sizeof(int) * size);
	*keep = malloc(sizeof(int) * size);
	if (!*indices || !*length || !*previous || !*keep)
		return (1);
	return (0);
}

void	sort_lis(t_data *data)
{
	int	size;
	int	*indices;
	int	*length;
	int	*previous;
	int	*keep;
	int	i;

	size = stack_size(data->stack_a);
	if (size <= 5)
	{
		sort_small(data);
		return ;
	}
	if (allocate_arrays(size, &indices, &length, &previous, &keep))
	{
		free(indices);
		free(length);
		free(previous);
		free(keep);
		sort_radix(data);
		return ;
	}
	i = 0;
	while (i < size)
		keep[i++] = 0;
	move_lis_to_flags(data->stack_a, size, indices, keep, length, previous);
	push_non_lis(data, keep, size);
	while (data->stack_b)
		push_cheapest(data);
	rotate_min_to_top(data);
	free(indices);
	free(length);
	free(previous);
	free(keep);
}
