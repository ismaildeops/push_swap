#include "push_swap.h"

 t_node	*new_node(int value)
{
	t_node	*node;

	node = malloc(sizeof(t_node));
	if (!node)
		return (NULL);
	node->value = value;
	node->index = 0;
	node->next = NULL;
	return (node);
}

void	add_back(t_node **stack, t_node *node)
{
	t_node	*last;

	if (!stack || !node)
		return ;
	node->next = NULL;
	if (!*stack)
	{
		*stack = node;
		return ;
	}
	last = *stack;
	while (last->next)
		last = last->next;
	last->next = node;
}

int	stack_size(t_node *stack)
{
	int	count;

	count = 0;
	while (stack)
	{
		count++;
		stack = stack->next;
	}
	return (count);
}

int	is_sorted(t_node *stack)
{
	while (stack && stack->next)
	{
		if (stack->value > stack->next->value)
			return (0);
		stack = stack->next;
	}
	return (1);
}

void	free_stack(t_node **stack)
{
	t_node	*tmp;

	if (!stack)
		return ;
	while (*stack)
	{
		tmp = (*stack)->next;
		free(*stack);
		*stack = tmp;
	}
}

void	init_data(t_data *data)
{
	data->stack_a = NULL;
	data->stack_b = NULL;
	data->mode = MODE_ADAPTIVE;
	data->bench = 0;
	data->ops.sa = 0;
	data->ops.sb = 0;
	data->ops.ss = 0;
	data->ops.pa = 0;
	data->ops.pb = 0;
	data->ops.ra = 0;
	data->ops.rb = 0;
	data->ops.rr = 0;
	data->ops.rra = 0;
	data->ops.rrb = 0;
	data->ops.rrr = 0;
}
