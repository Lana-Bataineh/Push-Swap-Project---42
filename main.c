/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aal-mata <aal-mata@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 14:10:15 by aal-mata          #+#    #+#             */
/*   Updated: 2026/12/14 14:11:26 by aal-mata         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

static void	free_stack(t_stack *stack)
{
	t_node	*node;

	if (stack == NULL)
		return ;
	while (stack->top != NULL)
	{
		node = pop_top(stack);
		free(node);
	}
}

static void	ft_bzero(void *s, size_t n)
{
	size_t			i;
	unsigned char	*ptr;

	ptr = (unsigned char *)s;
	i = 0;
	while (i < n)
	{
		ptr[i] = 0;
		i++;
	}
}

int	main(int argc, char **argv)
{
	t_data	data;

	ft_bzero(&data, sizeof(t_data));
	if (!parse_flags(argc, argv, &data))
	{
		free_stack(&data.a);
		ft_putstr_fd("Error\n", 2);
		return (1);
	}
	if (data.a.size == 0)
		return (0);
	assign_index(&data.a);
	run_strategy(&data);
	if (data.flag_bench)
		print_bench_data(&data);
	free_stack(&data.a);
	free_stack(&data.b);
	return (0);
}
