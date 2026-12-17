/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate_operations.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lalbatai <lalbatai@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 11:59:19 by lalbatai          #+#    #+#             */
/*   Updated: 2026/11/25 12:43:08 by lalbatai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

static void	rotate_stack(t_stack *stack)
{
	t_node	*node;

	if (stack != NULL && stack->size >= 2)
	{
		node = pop_top(stack);
		push_bottom(stack, node);
	}
}

void	ra(t_data *status)
{
	if (status->a.size >= 2)
	{
		rotate_stack(&status->a);
		status->bench.ra++;
		status->bench.total_op++;
		write(1, "ra\n", 3);
	}
}

void	rb(t_data *status)
{
	if (status->b.size >= 2)
	{
		rotate_stack(&status->b);
		status->bench.rb++;
		status->bench.total_op++;
		write(1, "rb\n", 3);
	}
}

void	rr(t_data *status)
{
	if (status->a.size >= 2 && status->b.size >= 2)
	{
		rotate_stack(&status->a);
		rotate_stack(&status->b);
		status->bench.rr++;
		status->bench.total_op++;
		write(1, "rr\n", 3);
	}
}
