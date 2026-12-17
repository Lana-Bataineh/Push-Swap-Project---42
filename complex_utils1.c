/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_utils1.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lalbatai <lalbatai@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 12:47:47 by lalbatai          #+#    #+#             */
/*   Updated: 2026/12/02 12:50:39 by lalbatai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

void	update_nodes_position(t_stack *stack)
{
	t_node	*current;
	int		position;

	if (stack == NULL || stack->size == 0)
		return ;
	position = 0;
	current = stack->top;
	while (current != NULL)
	{
		current->current_pos = position;
		if (position <= (stack->size) / 2)
			current->is_above_mid = true;
		else
			current->is_above_mid = false;
		current = current->next;
		position++;
	}
}

t_node	*find_max_node(t_stack *stack)
{
	t_node	*current;
	t_node	*max_node;
	int		max_index;

	if (stack == NULL || stack->size == 0)
		return (NULL);
	current = stack->top;
	max_node = current;
	max_index = current->index;
	while (current != NULL)
	{
		if (current->index > max_index)
		{
			max_index = current->index;
			max_node = current;
		}
		current = current->next;
	}
	return (max_node);
}

static t_node	*find_best_b_target(t_stack *stack_b, t_node *node_a)
{
	t_node	*current;
	t_node	*matched_index;
	int		temp_index;

	if (stack_b == NULL || stack_b->size == 0 || node_a == NULL)
		return (NULL);
	temp_index = -1;
	matched_index = NULL;
	current = stack_b->top;
	while (current != NULL)
	{
		if (current->index < node_a->index && current->index > temp_index)
		{
			temp_index = current->index;
			matched_index = current;
		}
		current = current->next;
	}
	if (temp_index == -1)
		matched_index = find_max_node(stack_b);
	return (matched_index);
}

void	set_target_node_a(t_stack *stack_a, t_stack *stack_b)
{
	t_node	*current;

	if (stack_a == NULL || stack_a->size == 0 || stack_b == NULL
		|| stack_b->size == 0)
		return ;
	current = stack_a->top;
	while (current != NULL)
	{
		current->target_node = find_best_b_target(stack_b, current);
		current = current->next;
	}
}

t_node	*find_cheapest_node(t_stack *stack)
{
	t_node	*current;
	t_node	*min_cost_node;
	int		min_cost;

	if (stack == NULL || stack->size == 0)
		return (NULL);
	current = stack->top;
	min_cost_node = current;
	min_cost = current->move_cost;
	while (current != NULL)
	{
		if (min_cost <= 1)
			return (min_cost_node);
		if (current->move_cost <= min_cost)
		{
			min_cost = current->move_cost;
			min_cost_node = current;
		}
		current = current->next;
	}
	return (min_cost_node);
}
