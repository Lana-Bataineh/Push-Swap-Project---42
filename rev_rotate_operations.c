/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rev_rotate_operations.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lalbatai <lalbatai@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 12:17:25 by lalbatai          #+#    #+#             */
/*   Updated: 2026/11/25 12:45:59 by lalbatai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

static void	rev_rotate_stack(t_stack *stack)
{
	t_node	*node;

	if (stack != NULL && stack->size >= 2)
	{
		node = pop_bottom(stack);
		push_top(stack, node);
	}
}

void	rra(t_data *status)
{
	if (status->a.size >= 2)
	{
		rev_rotate_stack(&status->a);
		status->bench.rra++;
		status->bench.total_op++;
		write(1, "rra\n", 4);
	}
}

void	rrb(t_data *status)
{
	if (status->b.size >= 2)
	{
		rev_rotate_stack(&status->b);
		status->bench.rrb++;
		status->bench.total_op++;
		write(1, "rrb\n", 4);
	}
}

void	rrr(t_data *status)
{
	if (status->a.size >= 2 && status->b.size >= 2)
	{
		rev_rotate_stack(&status->a);
		rev_rotate_stack(&status->b);
		status->bench.rrr++;
		status->bench.total_op++;
		write(1, "rrr\n", 4);
	}
}
