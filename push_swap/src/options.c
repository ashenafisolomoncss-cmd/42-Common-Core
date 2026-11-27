/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   options.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahailu <ahailu@student.42roma.it>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:07:44 by ahailu            #+#    #+#             */
/*   Updated: 2026/11/27 15:07:44 by ahailu           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	str_equal(const char *left, const char *right)
{
	while (*left != '\0' && *left == *right)
	{
		left++;
		right++;
	}
	return (*left == *right);
}

static t_strategy	get_strategy(const char *arg)
{
	if (str_equal(arg, "--simple"))
		return (STRATEGY_SIMPLE);
	if (str_equal(arg, "--medium"))
		return (STRATEGY_MEDIUM);
	if (str_equal(arg, "--complex"))
		return (STRATEGY_COMPLEX);
	if (str_equal(arg, "--adaptive"))
		return (STRATEGY_ADAPTIVE);
	return (STRATEGY_UNSET);
}

int	parse_option(const char *arg, t_options *options)
{
	t_strategy	strategy;

	if (str_equal(arg, "--bench"))
	{
		if (options->bench)
			return (0);
		options->bench = 1;
		return (1);
	}
	strategy = get_strategy(arg);
	if (strategy == STRATEGY_UNSET || options->strategy != STRATEGY_UNSET)
		return (0);
	options->strategy = strategy;
	return (1);
}
