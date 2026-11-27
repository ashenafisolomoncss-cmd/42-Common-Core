/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahailu <ahailu@student.42roma.it>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:07:44 by ahailu            #+#    #+#             */
/*   Updated: 2026/11/27 15:07:44 by ahailu           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rotate_a(t_stack *a, int count)
{
	while (count > 0)
	{
		ra(a);
		count--;
	}
	while (count < 0)
	{
		rra(a);
		count++;
	}
}

static void	rotate_b(t_stack *b, int count)
{
	while (count > 0)
	{
		rb(b);
		count--;
	}
	while (count < 0)
	{
		rrb(b);
		count++;
	}
}

static void	apply_plan(t_stack *a, t_stack *b, int up_a, int up_b)
{
	while (up_a > 0 && up_b > 0)
	{
		rr(a, b);
		up_a--;
		up_b--;
	}
	while (up_a < 0 && up_b < 0)
	{
		rrr(a, b);
		up_a++;
		up_b++;
	}
	rotate_a(a, up_a);
	rotate_b(b, up_b);
	pb(a, b);
}

void	sort_simple(t_stack *a, t_stack *b)
{
	int	plan[3];
	int	maximum;

	if (a->size < 2)
		return ;
	pb(a, b);
	while (a->size > 0)
	{
		find_cheapest(a, b, plan);
		apply_plan(a, b, plan[1], plan[2]);
	}
	maximum = index_of_max(b);
	if (maximum > b->size / 2)
		maximum -= b->size;
	rotate_b(b, maximum);
	while (b->size > 0)
		pa(a, b);
}
