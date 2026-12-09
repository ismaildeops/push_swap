/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_rotate.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilaakoub <ilaakoub@student.1337.ma>        +#+  +#+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 11:50:59 by ilaakoub          #+#    #+#             */
/*   Updated: 2026/12/08 11:50:59 by ilaakoub         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rotate_up(t_node **stack)
{
	t_node	*first;
	t_node	*last;

	if (!stack || !*stack || !(*stack)->next)
		return ;
	first = *stack;
	*stack = first->next;
	first->next = NULL;
	last = *stack;
	while (last->next)
		last = last->next;
	last->next = first;
}

void	ra(t_data *data)
{
	rotate_up(&data->stack_a);
	data->ops.ra++;
	write(1, "ra\n", 3);
}

void	rb(t_data *data)
{
	rotate_up(&data->stack_b);
	data->ops.rb++;
	write(1, "rb\n", 3);
}

void	rr(t_data *data)
{
	rotate_up(&data->stack_a);
	rotate_up(&data->stack_b);
	data->ops.rr++;
	write(1, "rr\n", 3);
}
