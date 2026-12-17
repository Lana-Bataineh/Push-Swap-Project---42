/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lalbatai <lalbatai@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 10:30:06 by lalbatai          #+#    #+#             */
/*   Updated: 2026/12/02 13:04:43 by lalbatai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdbool.h>
# include <stdlib.h>
# include <unistd.h>

typedef enum e_strategy
{
	STRAT_ADAPTIVE,
	STRAT_SIMPLE,
	STRAT_MEDIUM,
	STRAT_COMPLEX
}					t_strategy;

// used to create nodes for the doubley linked list
typedef struct s_node
{
	int				value;
	int				index;
	int				current_pos;
	int				move_cost;
	bool			is_above_mid;
	struct s_node	*next;
	struct s_node	*prev;
	struct s_node	*target_node;

}					t_node;

// to define the structure of the stack
typedef struct s_stack
{
	t_node			*top;
	t_node			*bottom;
	int				size;
}					t_stack;

// save details of the statistics of the program execution result
typedef struct s_bench
{
	int				sa;
	int				sb;
	int				ss;
	int				pa;
	int				pb;
	int				ra;
	int				rb;
	int				rr;
	int				rra;
	int				rrb;
	int				rrr;
	int				total_op;
	double			disorder_val;
	char			*strategy_name;
}					t_bench;

typedef struct s_data
{
	t_stack			a;
	t_stack			b;
	t_bench			bench;
	bool			flag_bench;
	t_strategy		flag_strategy;
}					t_data;

// functions definition :
t_node				*new_node(int value);
t_node				*pop_top(t_stack *stack);
t_node				*pop_bottom(t_stack *stack);
void				push_top(t_stack *stack, t_node *node);
void				push_bottom(t_stack *stack, t_node *node);

void				sa(t_data *status);
void				sb(t_data *status);
void				ss(t_data *status);

void				pa(t_data *status);
void				pb(t_data *status);

void				ra(t_data *status);
void				rb(t_data *status);
void				rr(t_data *status);

void				rra(t_data *status);
void				rrb(t_data *status);
void				rrr(t_data *status);

// some libft functions :
void				ft_putstr_fd(char *s, int fd);
void				ft_putnbr_fd(int n, int fd);
char				*ft_itoa(int n);

// matrices functions :
bool				is_sorted(t_stack *stack);
double				compute_disorder(t_stack *stack);
void				print_bench_data(t_data *data);
void				run_strategy(t_data *data);

// parsing functions :
bool				parse_flags(int argc, char **argv, t_data *data);
bool				parse_numbers(int index, char **argv, t_data *data);

// indexing :
void				assign_index(t_stack *stack);
int					find_min_pos(t_stack *stack);
void				bring_min_to_top(t_data *data);

// split :
char				**ft_split(char const *s, char c);
void				free_all_split(char **r);

// simple sort utils
void				sort_two(t_data *data);
void				sort_three(t_data *data);
void				sort_five(t_data *data);

// complex sort functions
void				sort_complex(t_data *data);
void				update_nodes_position(t_stack *stack);
void				set_move_cost(t_stack *stack_a, t_stack *stack_b);
void				set_target_node_a(t_stack *stack_a, t_stack *stack_b);
void				above_mid_rotation(t_data *data, t_node *cheapest,
						t_node *target);
void				under_mid_rotation(t_data *data, t_node *cheapest,
						t_node *target);
void				different_side_rotation(t_data *data, t_node *cheapest,
						t_node *target);
void				rotate_to_top(t_data *data, t_node *cheapest);
t_node				*find_min_node(t_stack *stack);
t_node				*find_max_node(t_stack *stack);
t_node				*find_cheapest_node(t_stack *stack);

// medium sort functions
void				sort_medium(t_data *data);

// simple sort functioins
void				sort_simple(t_data *data);

#endif
