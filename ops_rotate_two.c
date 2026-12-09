/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_rotate_two.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilaakoub <ilaakoub@student.1337.ma>        +#+  +#+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 11:26:00 by ilaakoub          #+#    #+#             */
/*   Updated: 2026/12/08 11:26:00 by ilaakoub         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rotate_down(t_node **stack)
{
	t_node	*prev;
	t_node	*last;

	if (!stack || !*stack || !(*stack)->next)
		return ;
	prev = NULL;
	last = *stack;
	while (last->next)
	{
		prev = last;
		last = last->next;
	}
	prev->next = NULL;
	last->next = *stack;
	*stack = last;
}

void	rra(t_data *data)
{
	rotate_down(&data->stack_a);
	data->ops.rra++;
	write(1, "rra\n", 4);
}

void	rrb(t_data *data)
{
	rotate_down(&data->stack_b);
	data->ops.rrb++;
	write(1, "rrb\n", 4);
}

void	rrr(t_data *data)
{
	rotate_down(&data->stack_a);
	rotate_down(&data->stack_b);
	data->ops.rrr++;
	write(1, "rrr\n", 4);
}
