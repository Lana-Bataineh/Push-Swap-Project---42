/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lalbatai <lalbatai@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 12:48:34 by lalbatai          #+#    #+#             */
/*   Updated: 2026/12/02 14:37:51 by lalbatai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

void	rotate_to_top(t_data *data, t_node *cheapest)
{
	t_node	*target;

	if (data == NULL || cheapest == NULL)
		return ;
	target = cheapest->target_node;
	if (cheapest->is_above_mid && target->is_above_mid)
		above_mid_rotation(data, cheapest, target);
	else if (!cheapest->is_above_mid && !target->is_above_mid)
		under_mid_rotation(data, cheapest, target);
	else
		different_side_rotation(data, cheapest, target);
}

t_node	*find_min_node(t_stack *stack)
{
	t_node	*current;
	t_node	*min_node;
	int		min_index;

	if (stack == NULL || stack->size == 0)
		return (NULL);
	current = stack->top;
	min_node = current;
	min_index = current->index;
	while (current != NULL)
	{
		if (current->index < min_index)
		{
			min_index = current->index;
			min_node = current;
		}
		current = current->next;
	}
	return (min_node);
}

static t_node	*find_best_a_target(t_stack *stack_a, t_node *node_b)
{
	t_node	*current;
	t_node	*matched_index;
	long	temp_index;

	if (stack_a == NULL || stack_a->size == 0 || node_b == NULL)
		return (NULL);
	matched_index = NULL;
	current = stack_a->top;
	temp_index = 2147483648L;
	while (current != NULL)
	{
		if (current->index > node_b->index && current->index < temp_index)
		{
			temp_index = current->index;
			matched_index = current;
		}
		current = current->next;
	}
	if (matched_index == NULL)
		matched_index = find_min_node(stack_a);
	return (matched_index);
}

static void	move_b_to_a(t_data *data)
{
	t_node	*target;

	if (data == NULL)
		return ;
	target = find_best_a_target(&data->a, data->b.top);
	if (target == NULL)
		return ;
	while (data->a.top != target)
	{
		if (target->is_above_mid)
			ra(data);
		else
			rra(data);
	}
	pa(data);
}

void	sort_complex(t_data *data)
{
	if (data == NULL || data->a.size == 0 || data->a.size == 1
		|| is_sorted(&data->a))
		return ;
	if (data->a.size > 3)
		pb(data);
	if (data->a.size > 3)
		pb(data);
	while (data->a.size > 3)
	{
		update_nodes_position(&data->a);
		update_nodes_position(&data->b);
		set_target_node_a(&data->a, &data->b);
		set_move_cost(&data->a, &data->b);
		rotate_to_top(data, find_cheapest_node(&data->a));
		pb(data);
	}
	sort_three(data);
	while (data->b.size > 0)
	{
		update_nodes_position(&data->a);
		move_b_to_a(data);
	}
	bring_min_to_top(data);
}
