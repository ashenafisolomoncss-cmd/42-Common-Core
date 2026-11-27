/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahailu <ahailu@student.42roma.it>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:07:44 by ahailu            #+#    #+#             */
/*   Updated: 2026/11/27 15:40:00 by ahailu           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stddef.h>

static int	chunk_width(int size)
{
	int	width;

	width = 1;
	while ((long long)width * width < size)
		width++;
	return (width);
}

static void	push_chunks(t_stack *a, t_stack *b, int width)
{
	long long	limit;
	int			count;

	limit = width;
	count = 0;
	while (a->size > 0)
	{
		if (a->top->rank < limit)
		{
			pb(a, b);
			if (b->top->rank < limit - width / 2)
				rb(b);
			count++;
			if (count == width)
			{
				limit += width;
				count = 0;
			}
		}
		else
			ra(a);
	}
}

static int	max_position(const t_stack *b)
{
	const t_node	*node;
	int				maximum;
	int				position;
	int				i;

	node = b->top;
	maximum = node->rank;
	position = 0;
	i = 0;
	while (node != NULL)
	{
		if (node->rank > maximum)
		{
			maximum = node->rank;
			position = i;
		}
		node = node->next;
		i++;
	}
	return (position);
}

static void	pull_max(t_stack *a, t_stack *b)
{
	int	position;

	position = max_position(b);
	if (position <= b->size / 2)
	{
		while (position-- > 0)
			rb(b);
	}
	else
	{
		while (position++ < b->size)
			rrb(b);
	}
	pa(a, b);
}

void	sort_medium(t_stack *a, t_stack *b)
{
	int	width;

	width = chunk_width(a->size);
	assign_ranks(a);
	push_chunks(a, b, width);
	while (b->size > 0)
		pull_max(a, b);
}
