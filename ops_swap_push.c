/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_swap_push.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilaakoub <ilaakoub@student.1337.ma>        +#+  +#+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 11:26:00 by ilaakoub          #+#    #+#             */
/*   Updated: 2026/12/08 11:26:00 by ilaakoub         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	swap_top(t_node **stack)
{
	t_node	*first;
	t_node	*second;

	if (!stack || !*stack || !(*stack)->next)
		return ;
	first = *stack;
	second = first->next;
	first->next = second->next;
	second->next = first;
	*stack = second;
}

void	sa(t_data *data)
{
	swap_top(&data->stack_a);
	data->ops.sa++;
	write(1, "sa\n", 3);
}

void	sb(t_data *data)
{
	swap_top(&data->stack_b);
	data->ops.sb++;
	write(1, "sb\n", 3);
}

void	ss(t_data *data)
{
	swap_top(&data->stack_a);
	swap_top(&data->stack_b);
	data->ops.ss++;
	write(1, "ss\n", 3);
}
