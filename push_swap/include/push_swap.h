/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahailu <ahailu@student.42roma.it>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:07:44 by ahailu            #+#    #+#             */
/*   Updated: 2026/11/27 15:07:44 by ahailu           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

typedef struct s_node
{
	int				value;
	int				rank;
	struct s_node	*next;
}	t_node;

typedef enum e_move
{
	MOVE_SA,
	MOVE_SB,
	MOVE_SS,
	MOVE_PA,
	MOVE_PB,
	MOVE_RA,
	MOVE_RB,
	MOVE_RR,
	MOVE_RRA,
	MOVE_RRB,
	MOVE_RRR,
	MOVE_COUNT
}	t_move;

typedef struct s_moves
{
	unsigned long long	total;
	unsigned long long	counts[MOVE_COUNT];
}	t_moves;

typedef struct s_stack
{
	t_node	*top;
	int		size;
	t_moves	*moves;
}	t_stack;

typedef enum e_strategy
{
	STRATEGY_UNSET,
	STRATEGY_SIMPLE,
	STRATEGY_MEDIUM,
	STRATEGY_COMPLEX,
	STRATEGY_ADAPTIVE
}	t_strategy;

typedef struct s_options
{
	t_strategy	strategy;
	int			bench;
}	t_options;

int		parse_option(const char *arg, t_options *options);
void	stack_init(t_stack *stack);
int		stack_append(t_stack *stack, int number);
void	stack_clear(t_stack *stack);
int		stack_contains(const t_stack *stack, int number);
void	sa(t_stack *a);
void	sb(t_stack *b);
void	ss(t_stack *a, t_stack *b);
void	pa(t_stack *a, t_stack *b);
void	pb(t_stack *a, t_stack *b);
void	ra(t_stack *a);
void	rb(t_stack *b);
void	rr(t_stack *a, t_stack *b);
void	rra(t_stack *a);
void	rrb(t_stack *b);
void	rrr(t_stack *a, t_stack *b);
double	compute_disorder(const t_stack *a);
void	sort_simple(t_stack *a, t_stack *b);
int		index_of_max(const t_stack *stack);
void	find_cheapest(const t_stack *a, const t_stack *b, int plan[3]);
void	assign_ranks(t_stack *stack);
void	sort_medium(t_stack *a, t_stack *b);
void	sort_complex(t_stack *a, t_stack *b);
void	sort_small(t_stack *a, t_stack *b);

void	moves_init(t_moves *moves);
void	emit_move(const t_stack *stack, t_move move);
void	write_move_name(int fd, t_move move);
void	print_bench(double disorder, t_strategy requested,
			t_strategy chosen, const t_moves *moves);

#endif
