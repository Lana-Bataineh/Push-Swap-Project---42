/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_utils2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lalbatai <lalbatai@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 12:47:56 by lalbatai          #+#    #+#             */
/*   Updated: 2026/12/02 12:53:47 by lalbatai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

static int	find_move_cost(t_node *node_a, int cost_a, int cost_b)
{
	int	total_cost;

	total_cost = 0;
	if ((node_a->is_above_mid && node_a->target_node->is_above_mid)
		|| (!node_a->is_above_mid && !node_a->target_node->is_above_mid))
	{
		if (cost_a >= cost_b)
			total_cost = cost_a;
		else
			total_cost = cost_b;
	}
	else
		total_cost = cost_a + cost_b;
	return (total_cost);
}

void	set_move_cost(t_stack *stack_a, t_stack *stack_b)
{
	t_node	*current;
	int		cost_a;
	int		cost_b;

	if (stack_a == NULL || stack_a->size == 0 || stack_b == NULL
		|| stack_b->size == 0)
		return ;
	current = stack_a->top;
	while (current != NULL)
	{
		if (current->is_above_mid == true)
			cost_a = current->current_pos;
		else
			cost_a = stack_a->size - current->current_pos;
		if (current->target_node->is_above_mid == true)
			cost_b = current->target_node->current_pos;
		else
			cost_b = stack_b->size - current->target_node->current_pos;
		current->move_cost = find_move_cost(current, cost_a, cost_b);
		current = current->next;
	}
}

void	above_mid_rotation(t_data *data, t_node *cheapest, t_node *target)
{
	if (data == NULL || cheapest == NULL || target == NULL)
		return ;
	while (data->a.top != cheapest && data->b.top != target)
		rr(data);
	while (data->a.top != cheapest)
		ra(data);
	while (data->b.top != target)
		rb(data);
}

void	under_mid_rotation(t_data *data, t_node *cheapest, t_node *target)
{
	if (data == NULL || cheapest == NULL || target == NULL)
		return ;
	while (data->a.top != cheapest && data->b.top != target)
		rrr(data);
	while (data->a.top != cheapest)
		rra(data);
	while (data->b.top != target)
		rrb(data);
}

void	different_side_rotation(t_data *data, t_node *cheapest, t_node *target)
{
	if (data == NULL || cheapest == NULL || target == NULL)
		return ;
	while (data->a.top != cheapest)
	{
		if (cheapest->is_above_mid)
			ra(data);
		else
			rra(data);
	}
	while (data->b.top != target)
	{
		if (target->is_above_mid)
			rb(data);
		else
			rrb(data);
	}
}
