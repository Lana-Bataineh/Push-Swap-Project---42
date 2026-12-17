/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lalbatai <lalbatai@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 10:08:48 by lalbatai          #+#    #+#             */
/*   Updated: 2026/12/13 13:57:23 by lalbatai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

static int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	i;

	i = 0;
	if (n == 0)
		return (0);
	else
	{
		while (s1[i] && s2[i] && (s1[i] == s2[i]) && i < (n - 1))
		{
			i++;
		}
		return ((unsigned char)s1[i] - (unsigned char)s2[i]);
	}
}

static bool	set_strategy(char *argv, t_data *data, int *strat_count)
{
	if (ft_strncmp(argv, "--simple", 9) == 0)
		data->flag_strategy = STRAT_SIMPLE;
	else if (ft_strncmp(argv, "--medium", 9) == 0)
		data->flag_strategy = STRAT_MEDIUM;
	else if (ft_strncmp(argv, "--complex", 10) == 0)
		data->flag_strategy = STRAT_COMPLEX;
	else if (ft_strncmp(argv, "--adaptive", 11) == 0)
		data->flag_strategy = STRAT_ADAPTIVE;
	else
		return (false);
	(*strat_count)++;
	return (true);
}

static bool	check_flag(int index, char **argv, t_data *data, int *strat_count)
{
	if (ft_strncmp(argv[index], "--", 2) == 0)
	{
		if (ft_strncmp(argv[index], "--bench", 8) == 0)
		{
			if (data->flag_bench == false)
				data->flag_bench = true;
			else
				return (false);
		}
		else if (!set_strategy(argv[index], data, strat_count))
			return (false);
	}
	return (true);
}

bool	parse_flags(int argc, char **argv, t_data *data)
{
	int	i;
	int	strat_count;

	strat_count = 0;
	i = 1;
	while (i < argc)
	{
		if (ft_strncmp(argv[i], "--", 2) == 0)
		{
			if (!check_flag(i, argv, data, &strat_count))
				return (false);
		}
		else if (!parse_numbers(i, argv, data))
			return (false);
		i++;
	}
	if (strat_count > 1)
		return (false);
	return (true);
}
