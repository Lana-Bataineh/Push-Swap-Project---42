/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lalbatai <lalbatai@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:56:37 by lalbatai          #+#    #+#             */
/*   Updated: 2026/12/01 10:19:59 by lalbatai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

void	sort_two(t_data *data)
{
	if (data == NULL || is_sorted(&data->a) || data->a.size < 2)
		return ;
	if (data->a.top->index > data->a.top->next->index)
		sa(data);
}

void	sort_three(t_data *data)
{
	int	first;
	int	second;
	int	third;

	if (data == NULL || is_sorted(&data->a) || data->a.size != 3)
		return ;
	first = data->a.top->index;
	second = data->a.top->next->index;
	third = data->a.top->next->next->index;
	if (first > second && first > third)
		ra(data);
	else if (first < second && second > third)
		rra(data);
	sort_two(data);
}

void	sort_five(t_data *data)
{
	if (data == NULL || is_sorted(&data->a) || data->a.size < 4
		|| data->a.size > 5)
		return ;
	while (data->a.size > 3)
	{
		bring_min_to_top(data);
		pb(data);
	}
	sort_three(data);
	while (data->b.size > 0)
		pa(data);
}
