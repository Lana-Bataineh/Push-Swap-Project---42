/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_numbers.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lalbatai <lalbatai@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 16:15:35 by lalbatai          #+#    #+#             */
/*   Updated: 2026/12/13 14:00:17 by lalbatai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

static bool	is_valid_number(char *number)
{
	int	i;

	if (number == NULL || number[0] == '\0')
		return (false);
	i = 0;
	if (number[i] == '+' || number[i] == '-')
	{
		if (number[i + 1] < '0' || number[i + 1] > '9')
			return (false);
		i++;
	}
	while (number[i])
	{
		if (number[i] < '0' || number[i] > '9')
			return (false);
		i++;
	}
	return (true);
}

static long	ft_atol(const char *nptr)
{
	int		i;
	int		sign;
	long	result;

	i = 0;
	result = 0;
	sign = 1;
	while (nptr[i] == ' ' || (nptr[i] >= 9 && nptr[i] <= 13))
		i++;
	if (nptr[i] == '-' || nptr[i] == '+')
	{
		if (nptr[i] == '-')
			sign = -1;
		i++;
	}
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		result = result * 10 + (nptr[i] - '0');
		if (result > 2147483648)
			break ;
		i++;
	}
	return (result * sign);
}

static bool	has_duplicate(t_stack *stack, int number)
{
	t_node	*current;

	if (stack == NULL)
		return (false);
	current = stack->top;
	while (current != NULL)
	{
		if (current->value == number)
			return (true);
		current = current->next;
	}
	return (false);
}

static bool	token_to_stack(char **split_result, t_data *data)
{
	t_node	*added_node;
	long	value;
	int		i;

	if (split_result == NULL || data == NULL)
		return (false);
	i = 0;
	while (split_result[i] != NULL)
	{
		if (!is_valid_number(split_result[i]))
			return (false);
		else
		{
			value = ft_atol(split_result[i]);
			if (value < -2147483648 || value > 2147483647
				|| has_duplicate(&data->a, (int)value))
				return (false);
			added_node = new_node((int)value);
			if (added_node == NULL)
				return (false);
			push_bottom(&data->a, added_node);
		}
		i++;
	}
	return (true);
}

bool	parse_numbers(int index, char **argv, t_data *data)
{
	char	**split_result;

	if (argv == NULL || data == NULL)
		return (false);
	split_result = ft_split(argv[index], ' ');
	if (split_result == NULL)
		return (false);
	if (!token_to_stack(split_result, data))
	{
		free_all_split(split_result);
		return (false);
	}
	free_all_split(split_result);
	return (true);
}
