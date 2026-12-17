# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: aal-mata <aal-mata@learner.42.tech>        +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/13 14:26:09 by aal-mata          #+#    #+#              #
#    Updated: 2026/12/13 14:26:18 by aal-mata         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME	= push_swap

CC		= cc
CFLAGS	= -Wall -Wextra -Werror

SRCS	= apply_strategy.c libft_functions.c parse_numbers.c simple_utils.c \
		  split.c complex_utils1.c main.c push_operations.c sort_complex.c \
		  stack_utils.c complex_utils2.c sort_medium.c swap_operations.c \
		  metrics.c rev_rotate_operations.c indexing.c parse_args.c \
		  rotate_operations.c sort_simple.c

OBJS	= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re

