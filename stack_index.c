#include "push_swap.h"

void	stack_index(t_node *stack)
{
	t_node	*head;
	t_node	*current;
	int		rank;

	head = stack;
	while (stack)
	{
		rank = 0;
		current = head;
		while (current)
		{
			if (current->value < stack->value)
				rank++;
			current = current->next;
		}
		stack->index = rank;
		stack = stack->next;
	}
}

void	assign_index(t_node *stack)
{
	stack_index(stack);
}
