/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   apply_strategy.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lalbatai <lalbatai@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:08:18 by lalbatai          #+#    #+#             */
/*   Updated: 2026/12/14 15:36:30 by aal-mata         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

static void	run_cases(t_data *data)
{
	if (data->a.size == 2)
	{
		data->bench.strategy_name = "Adaptive / O(n^2)";
		sort_two(data);
	}
	else if (data->a.size == 3)
	{
		data->bench.strategy_name = "Adaptive / O(n^2)";
		sort_three(data);
	}
	else if (data->a.size == 5 || data->a.size == 4)
	{
		data->bench.strategy_name = "Adaptive / O(n^2)";
		sort_five(data);
	}
}

static void	run_adaptive(t_data *data)
{
	if (data == NULL)
		return ;
	if (data->a.size <= 5)
	{
		run_cases(data);
	}
	else if (data->bench.disorder_val < 0.2)
	{
		data->bench.strategy_name = "Adaptive / O(n^2)";
		sort_simple(data);
	}
	else if (data->bench.disorder_val < 0.5)
	{
		data->bench.strategy_name = "Adaptive / O(n\xe2\x88\x9an)";
		sort_medium(data);
	}
	else
	{
		data->bench.strategy_name = "Adaptive / O(n log n)";
		sort_complex(data);
	}
}

void	run_strategy(t_data *data)
{
	if (data == NULL)
		return ;
	data->bench.disorder_val = compute_disorder(&data->a);
	if (data->flag_strategy == STRAT_SIMPLE)
	{
		data->bench.strategy_name = "Simple / O(n^2)";
		sort_simple(data);
	}
	else if (data->flag_strategy == STRAT_MEDIUM)
	{
		data->bench.strategy_name = "Medium / O(n\xe2\x88\x9an)";
		sort_medium(data);
	}
	else if (data->flag_strategy == STRAT_COMPLEX)
	{
		data->bench.strategy_name = "Complex / O(n log n)";
		sort_complex(data);
	}
	else
		run_adaptive(data);
}
