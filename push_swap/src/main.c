/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahailu <ahailu@student.42roma.it>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:07:44 by ahailu            #+#    #+#             */
/*   Updated: 2026/11/27 15:07:44 by ahailu           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <limits.h>
#include <unistd.h>

static int	parse_int(const char *text, int *value)
{
	long long	result;
	int			sign;

	result = 0;
	sign = 1;
	if (*text == '-')
		sign = -1;
	if (*text == '-' || *text == '+')
		text++;
	if (*text == '\0')
		return (0);
	while (*text != '\0')
	{
		if (*text < '0' || *text > '9')
			return (0);
		result = result * 10 + sign * (*text - '0');
		if (result < INT_MIN || result > INT_MAX)
			return (0);
		text++;
	}
	*value = (int)result;
	return (1);
}

static int	load_args(int argc, char **argv, t_stack *a, t_options *options)
{
	int	i;
	int	number;

	i = 1;
	while (i < argc)
	{
		if (argv[i][0] == '-' && argv[i][1] == '-')
		{
			if (!parse_option(argv[i], options))
				return (0);
		}
		else if (!parse_int(argv[i], &number) || stack_contains(a, number)
			|| !stack_append(a, number))
			return (0);
		i++;
	}
	if (options->strategy == STRATEGY_UNSET)
		options->strategy = STRATEGY_ADAPTIVE;
	return (1);
}

static t_strategy	choose_strategy(t_strategy strategy, double disorder)
{
	if (strategy != STRATEGY_ADAPTIVE)
		return (strategy);
	if (disorder < 0.2)
		return (STRATEGY_SIMPLE);
	if (disorder < 0.5)
		return (STRATEGY_MEDIUM);
	return (STRATEGY_COMPLEX);
}

static void	sort_stacks(t_stack *a, t_stack *b, const t_options *options)
{
	double		disorder;
	t_strategy	chosen;
	t_moves		moves;

	disorder = compute_disorder(a);
	chosen = choose_strategy(options->strategy, disorder);
	if (options->bench)
	{
		moves_init(&moves);
		a->moves = &moves;
		b->moves = &moves;
	}
	if (disorder > 0.0 && a->size <= 5)
		sort_small(a, b);
	else if (disorder > 0.0 && chosen == STRATEGY_SIMPLE)
		sort_simple(a, b);
	else if (disorder > 0.0 && chosen == STRATEGY_MEDIUM)
		sort_medium(a, b);
	else if (disorder > 0.0 && chosen == STRATEGY_COMPLEX)
		sort_complex(a, b);
	if (options->bench)
		print_bench(disorder, options->strategy, chosen, &moves);
	a->moves = NULL;
	b->moves = NULL;
}

int	main(int argc, char **argv)
{
	t_stack		a;
	t_stack		b;
	t_options	options;

	stack_init(&a);
	stack_init(&b);
	options.strategy = STRATEGY_UNSET;
	options.bench = 0;
	if (!load_args(argc, argv, &a, &options))
	{
		stack_clear(&a);
		write(2, "Error\n", 6);
		return (1);
	}
	sort_stacks(&a, &b, &options);
	stack_clear(&a);
	return (0);
}
