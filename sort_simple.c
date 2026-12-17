/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aal-mata <aal-mata@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 11:43:53 by aal-mata          #+#    #+#             */
/*   Updated: 2026/11/25 10:58:06 by aal-mata         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

void	sort_simple(t_data *data)
{
	if (data == NULL || is_sorted(&data->a))
		return ;
	while (data->a.size > 0 && !is_sorted(&data->a))
	{
		bring_min_to_top(data);
		pb(data);
	}
	while (data->b.size > 0)
		pa(data);
}
