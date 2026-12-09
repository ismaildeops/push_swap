/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_swap_push_two.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilaakoub <ilaakoub@student.1337.ma>        +#+  +#+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 11:46:11 by ilaakoub          #+#    #+#             */
/*   Updated: 2026/12/08 11:46:11 by ilaakoub         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	push_top(t_node **src, t_node **dst)
{
	t_node	*tmp;

	if (!src || !*src)
		return ;
	tmp = *src;
	*src = (*src)->next;
	tmp->next = *dst;
	*dst = tmp;
}

void	pa(t_data *data)
{
	push_top(&data->stack_b, &data->stack_a);
	data->ops.pa++;
	write(1, "pa\n", 3);
}

void	pb(t_data *data)
{
	push_top(&data->stack_a, &data->stack_b);
	data->ops.pb++;
	write(1, "pb\n", 3);
}