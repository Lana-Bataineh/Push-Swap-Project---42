/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   metrics.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lalbatai <lalbatai@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 14:36:00 by lalbatai          #+#    #+#             */
/*   Updated: 2026/11/25 17:00:21 by lalbatai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

bool	is_sorted(t_stack *stack)
{
	t_node	*current;

	if (stack == NULL || stack->size < 2)
		return (true);
	current = stack->top;
	while (current->next != NULL)
	{
		if (current->value > current->next->value)
			return (false);
		current = current->next;
	}
	return (true);
}

double	compute_disorder(t_stack *stack)
{
	t_node	*head;
	t_node	*tail;
	long	mistakes;
	long	total_pairs;

	mistakes = 0;
	total_pairs = 0;
	if (stack == NULL || stack->size < 2)
		return (0.0);
	head = stack->top;
	while (head->next != NULL)
	{
		tail = head->next;
		while (tail != NULL)
		{
			total_pairs++;
			if (head->value > tail->value)
				mistakes++;
			tail = tail->next;
		}
		head = head->next;
	}
	return ((double)mistakes / (double)total_pairs);
}

static void	print_disorder(double disorder_value)
{
	int	disorder;
	int	int_part;
	int	dec_part;

	disorder = (int)((disorder_value * 10000) + 0.5);
	int_part = disorder / 100;
	dec_part = disorder % 100;
	ft_putstr_fd("[bench] disorder: ", 2);
	ft_putnbr_fd(int_part, 2);
	write(2, ".", 1);
	if (dec_part < 10)
	{
		ft_putnbr_fd(0, 2);
		ft_putnbr_fd(dec_part, 2);
	}
	else
		ft_putnbr_fd(dec_part, 2);
	write(2, "%\n", 2);
}

static void	print_ops(t_data *data)
{
	ft_putstr_fd("[bench] sa: ", 2);
	ft_putnbr_fd(data->bench.sa, 2);
	ft_putstr_fd("  sb: ", 2);
	ft_putnbr_fd(data->bench.sb, 2);
	ft_putstr_fd("  ss: ", 2);
	ft_putnbr_fd(data->bench.ss, 2);
	ft_putstr_fd("  pa: ", 2);
	ft_putnbr_fd(data->bench.pa, 2);
	ft_putstr_fd("  pb: ", 2);
	ft_putnbr_fd(data->bench.pb, 2);
	ft_putstr_fd("\n[bench] ra: ", 2);
	ft_putnbr_fd(data->bench.ra, 2);
	ft_putstr_fd("  rb: ", 2);
	ft_putnbr_fd(data->bench.rb, 2);
	ft_putstr_fd("  rr: ", 2);
	ft_putnbr_fd(data->bench.rr, 2);
	ft_putstr_fd("  rra: ", 2);
	ft_putnbr_fd(data->bench.rra, 2);
	ft_putstr_fd("  rrb: ", 2);
	ft_putnbr_fd(data->bench.rrb, 2);
	ft_putstr_fd("  rrr: ", 2);
	ft_putnbr_fd(data->bench.rrr, 2);
	write(2, "\n", 1);
}

void	print_bench_data(t_data *data)
{
	if (!data->flag_bench)
		return ;
	print_disorder(data->bench.disorder_val);
	ft_putstr_fd("[bench] strategy: ", 2);
	ft_putstr_fd(data->bench.strategy_name, 2);
	write(2, "\n", 1);
	ft_putstr_fd("[bench] total_ops: ", 2);
	ft_putnbr_fd(data->bench.total_op, 2);
	write(2, "\n", 1);
	print_ops(data);
}
