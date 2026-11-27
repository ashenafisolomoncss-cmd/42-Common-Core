/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_cost.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahailu <ahailu@student.42roma.it>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:07:44 by ahailu            #+#    #+#             */
/*   Updated: 2026/11/27 15:07:44 by ahailu           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	index_of_max(const t_stack *stack)
{
	const t_node	*node;
	int				maximum;
	int				position;
	int				i;

	node = stack->top;
	maximum = node->value;
	position = 0;
	i = 0;
	while (node)
	{
		if (node->value > maximum)
		{
			maximum = node->value;
			position = i;
		}
		node = node->next;
		i++;
	}
	return (position);
}

static int	insertion_index(const t_stack *b, int value, int maximum)
{
	const t_node	*node;
	int				best_value;
	int				position;
	int				i;

	node = b->top;
	position = -1;
	best_value = 0;
	i = 0;
	while (node)
	{
		if (node->value < value && (position < 0 || node->value > best_value))
		{
			best_value = node->value;
			position = i;
		}
		node = node->next;
		i++;
	}
	if (position < 0)
		return (maximum);
	return (position);
}

static void	try_plan(int plan[3], int a, int b)
{
	int	cost;
	int	abs_a;
	int	abs_b;

	abs_a = a;
	abs_b = b;
	if (a < 0)
		abs_a = -a;
	if (b < 0)
		abs_b = -b;
	cost = abs_a + abs_b;
	if ((a >= 0 && b >= 0) || (a <= 0 && b <= 0))
	{
		cost = abs_a;
		if (abs_b > abs_a)
			cost = abs_b;
	}
	if (cost < plan[0])
	{
		plan[0] = cost;
		plan[1] = a;
		plan[2] = b;
	}
}

void	find_cheapest(const t_stack *a, const t_stack *b, int plan[3])
{
	const t_node	*node;
	int				i;
	int				target;
	int				maximum;

	plan[0] = a->size + b->size;
	maximum = index_of_max(b);
	node = a->top;
	i = 0;
	while (node)
	{
		target = insertion_index(b, node->value, maximum);
		try_plan(plan, i, target);
		try_plan(plan, i - a->size, target);
		try_plan(plan, i, target - b->size);
		try_plan(plan, i - a->size, target - b->size);
		if (plan[0] == 0)
			return ;
		node = node->next;
		i++;
	}
}
