/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lalbatai <lalbatai@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 11:43:53 by lalbatai          #+#    #+#             */
/*   Updated: 2026/11/25 10:58:06 by lalbatai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

t_node	*new_node(int value)
{
	t_node	*node;

	node = (t_node *)malloc(sizeof(t_node));
	if (node == NULL)
		return (NULL);
	node->value = value;
	node->index = -1;
	node->current_pos = -1;
	node->move_cost = -1;
	node->is_above_mid = true;
	node->next = NULL;
	node->prev = NULL;
	node->target_node = NULL;
	return (node);
}

void	push_top(t_stack *stack, t_node *node)
{
	t_node	*current;

	if (stack == NULL || node == NULL)
		return ;
	if (stack->size == 0)
	{
		node->next = NULL;
		node->prev = NULL;
		stack->top = node;
		stack->bottom = node;
	}
	else
	{
		current = stack->top;
		stack->top = node;
		stack->top->next = current;
		stack->top->prev = NULL;
		current->prev = stack->top;
	}
	stack->size++;
}

void	push_bottom(t_stack *stack, t_node *node)
{
	t_node	*current;

	if (stack == NULL || node == NULL)
		return ;
	if (stack->size == 0)
	{
		node->next = NULL;
		node->prev = NULL;
		stack->top = node;
		stack->bottom = node;
	}
	else
	{
		current = stack->bottom;
		stack->bottom = node;
		current->next = stack->bottom;
		stack->bottom->next = NULL;
		stack->bottom->prev = current;
	}
	stack->size++;
}

t_node	*pop_top(t_stack *stack)
{
	t_node	*poped;

	if (stack == NULL || stack->size == 0)
		return (NULL);
	if (stack->size < 2)
	{
		poped = stack->top;
		stack->top = NULL;
		stack->bottom = NULL;
	}
	else
	{
		poped = stack->top;
		stack->top = stack->top->next;
		stack->top->prev = NULL;
		poped->next = NULL;
	}
	stack->size--;
	return (poped);
}

t_node	*pop_bottom(t_stack *stack)
{
	t_node	*poped;

	if (stack == NULL || stack->size == 0)
		return (NULL);
	if (stack->size < 2)
	{
		poped = stack->bottom;
		stack->top = NULL;
		stack->bottom = NULL;
	}
	else
	{
		poped = stack->bottom;
		stack->bottom = stack->bottom->prev;
		stack->bottom->next = NULL;
		poped->prev = NULL;
	}
	stack->size--;
	return (poped);
}
