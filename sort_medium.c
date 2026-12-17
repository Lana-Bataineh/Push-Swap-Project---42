/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aal-mata <aal-mata@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 11:43:53 by aal-mata          #+#    #+#             */
/*   Updated: 2026/12/13 13:31:02 by aal-mata         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

static int	sqroot(int n)
{
	int	root;

	root = 1;
	while ((root + 1) * (root + 1) <= n)
		root++;
	return (root);
}

static void	push_chunks(t_data *data, int chunk)
{
	int	pushed;
	int	index;

	pushed = 0;
	while (data->a.size > 0)
	{
		index = data->a.top->index;
		if (index <= pushed)
		{
			pb(data);
			rb(data);
			pushed++;
		}
		else if (index <= pushed + chunk)
		{
			pb(data);
			pushed++;
		}
		else
			ra(data);
	}
}

static void	bring_max_b_to_top(t_data *data)
{
	t_node	*max;

	update_nodes_position(&data->b);
	max = find_max_node(&data->b);
	while (data->b.top != max)
	{
		if (max->is_above_mid)
			rb(data);
		else
			rrb(data);
	}
}

void	sort_medium(t_data *data)
{
	if (data == NULL || is_sorted(&data->a))
		return ;
	push_chunks(data, (sqroot(data->a.size) * 14) / 10);
	while (data->b.size > 0)
	{
		bring_max_b_to_top(data);
		pa(data);
	}
}
