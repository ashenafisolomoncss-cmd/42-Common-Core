/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   small.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahailu <ahailu@student.42roma.it>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:40:00 by ahailu            #+#    #+#             */
/*   Updated: 2026/11/27 15:40:00 by ahailu           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stddef.h>

static int	is_sorted(const t_stack *a)
{
	const t_node	*node;

	node = a->top;
	while (node != NULL && node->next != NULL)
	{
		if (node->value > node->next->value)
			return (0);
		node = node->next;
	}
	return (1);
}

static int	min_index(const t_stack *a)
{
	const t_node	*node;
	int				minimum;
	int				index;
	int				i;

	node = a->top;
	minimum = node->value;
	index = 0;
	i = 0;
	while (node != NULL)
	{
		if (node->value < minimum)
		{
			minimum = node->value;
			index = i;
		}
		node = node->next;
		i++;
	}
	return (index);
}

static void	sort_three(t_stack *a)
{
	int	first;
	int	second;
	int	third;

	first = a->top->value;
	second = a->top->next->value;
	third = a->top->next->next->value;
	if (first > second && first > third)
		ra(a);
	else if (second > first && second > third)
		rra(a);
	if (a->top->value > a->top->next->value)
		sa(a);
}

static void	push_min(t_stack *a, t_stack *b)
{
	int	index;

	index = min_index(a);
	if (index <= a->size / 2)
	{
		while (index-- > 0)
			ra(a);
	}
	else
	{
		while (index++ < a->size)
			rra(a);
	}
	pb(a, b);
}

void	sort_small(t_stack *a, t_stack *b)
{
	if (a->size == 2 && a->top->value > a->top->next->value)
		sa(a);
	while (a->size > 3 && !is_sorted(a))
		push_min(a, b);
	if (a->size == 3)
		sort_three(a);
	while (b->size > 0)
		pa(a, b);
}
