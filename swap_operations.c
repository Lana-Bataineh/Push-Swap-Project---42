/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap_operations.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lalbatai <lalbatai@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 10:59:23 by lalbatai          #+#    #+#             */
/*   Updated: 2026/11/25 11:42:41 by lalbatai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

static void	swap_stack(t_stack *stack)
{
	t_node	*first;
	t_node	*second;

	if (stack == NULL || stack->size < 2)
		return ;
	first = pop_top(stack);
	second = pop_top(stack);
	push_top(stack, first);
	push_top(stack, second);
}

void	sa(t_data *status)
{
	if (status->a.size >= 2)
	{
		swap_stack(&status->a);
		status->bench.sa++;
		status->bench.total_op++;
		write(1, "sa\n", 3);
	}
}

void	sb(t_data *status)
{
	if (status->b.size >= 2)
	{
		swap_stack(&status->b);
		status->bench.sb++;
		status->bench.total_op++;
		write(1, "sb\n", 3);
	}
}

void	ss(t_data *status)
{
	if (status->a.size >= 2 && status->b.size >= 2)
	{
		swap_stack(&status->a);
		swap_stack(&status->b);
		status->bench.ss++;
		status->bench.total_op++;
		write(1, "ss\n", 3);
	}
}
