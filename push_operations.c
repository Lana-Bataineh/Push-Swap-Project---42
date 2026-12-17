/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_operations.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lalbatai <lalbatai@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 11:43:50 by lalbatai          #+#    #+#             */
/*   Updated: 2026/11/25 11:58:51 by lalbatai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

void	pa(t_data *status)
{
	t_node	*node;

	if (status->b.size > 0)
	{
		node = pop_top(&status->b);
		push_top(&status->a, node);
		status->bench.pa++;
		status->bench.total_op++;
		write(1, "pa\n", 3);
	}
}

void	pb(t_data *status)
{
	t_node	*node;

	if (status->a.size > 0)
	{
		node = pop_top(&status->a);
		push_top(&status->b, node);
		status->bench.pb++;
		status->bench.total_op++;
		write(1, "pb\n", 3);
	}
}
