/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahailu <ahailu@student.42roma.it>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:07:44 by ahailu            #+#    #+#             */
/*   Updated: 2026/11/27 15:07:44 by ahailu           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <unistd.h>

static void	print_unsigned(unsigned long long value)
{
	char	digit;

	if (value >= 10)
		print_unsigned(value / 10);
	digit = '0' + value % 10;
	write(2, &digit, 1);
}

static void	print_disorder(double disorder)
{
	unsigned int	hundredths;
	char			decimal[2];

	hundredths = (unsigned int)(disorder * 10000.0 + 0.5);
	decimal[0] = '0' + (hundredths / 10) % 10;
	decimal[1] = '0' + hundredths % 10;
	write(2, "[bench] disorder: ", 18);
	print_unsigned(hundredths / 100);
	write(2, ".", 1);
	write(2, decimal, 2);
	write(2, "%\n", 2);
}

static void	print_strategy(t_strategy requested, t_strategy chosen)
{
	write(2, "[bench] strategy: ", 18);
	if (requested == STRATEGY_ADAPTIVE)
		write(2, "Adaptive -> ", 12);
	if (chosen == STRATEGY_SIMPLE)
		write(2, "Simple / O(n^2)\n", 16);
	else if (chosen == STRATEGY_MEDIUM)
		write(2, "Medium / O(n sqrt(n))\n", 22);
	else if (chosen == STRATEGY_COMPLEX)
		write(2, "Complex / O(n log n)\n", 21);
}

static void	print_counts(const t_moves *moves)
{
	int	i;

	i = 0;
	while (i < MOVE_COUNT)
	{
		write(2, "[bench] ", 8);
		write_move_name(2, i);
		write(2, ": ", 2);
		print_unsigned(moves->counts[i]);
		write(2, "\n", 1);
		i++;
	}
}

void	print_bench(double disorder, t_strategy requested,
		t_strategy chosen, const t_moves *moves)
{
	print_disorder(disorder);
	print_strategy(requested, chosen);
	write(2, "[bench] total_ops: ", 19);
	print_unsigned(moves->total);
	write(2, "\n", 1);
	print_counts(moves);
}
