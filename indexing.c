/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   indexing.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lalbatai <lalbatai@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 15:12:51 by lalbatai          #+#    #+#             */
/*   Updated: 2026/12/01 10:19:37 by lalbatai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

void	assign_index(t_stack *stack)
{
	t_node	*current;
	t_node	*compared;
	int		count;

	if (stack == NULL || stack->size == 0)
		return ;
	current = stack->top;
	while (current != NULL)
	{
		count = 0;
		compared = stack->top;
		while (compared != NULL)
		{
			if (current->value > compared->value)
				count++;
			compared = compared->next;
		}
		current->index = count;
		current = current->next;
	}
}

int	find_min_pos(t_stack *stack)
{
	t_node	*current;
	int		min_index;
	int		pos;
	int		i;

	if (stack == NULL || stack->size == 0)
		return (-1);
	pos = 0;
	i = 0;
	current = stack->top;
	min_index = current->index;
	while (current != NULL)
	{
		if (current->index < min_index)
		{
			min_index = current->index;
			pos = i;
		}
		i++;
		current = current->next;
	}
	return (pos);
}

void	bring_min_to_top(t_data *data)
{
	int	min_position;

	if (data == NULL || data->a.size < 2)
		return ;
	min_position = find_min_pos(&data->a);
	if (min_position <= (data->a.size) / 2)
	{
		while (min_position > 0)
		{
			ra(data);
			min_position--;
		}
	}
	else
	{
		while (min_position < data->a.size)
		{
			rra(data);
			min_position++;
		}
	}
}
