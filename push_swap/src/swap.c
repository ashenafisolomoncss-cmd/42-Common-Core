/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahailu <ahailu@student.42roma.it>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:07:44 by ahailu            #+#    #+#             */
/*   Updated: 2026/11/27 15:07:44 by ahailu           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	swap_top(t_stack *a)
{
	t_node	*first;
	t_node	*second;
	int		temp;

	if (a->size < 2)
		return (0);
	first = a->top;
	second = first->next;
	temp = first->value;
	first->value = second->value;
	second->value = temp;
	temp = first->rank;
	first->rank = second->rank;
	second->rank = temp;
	return (1);
}

void	sa(t_stack *a)
{
	if (swap_top(a))
		emit_move(a, MOVE_SA);
}

void	sb(t_stack *b)
{
	if (swap_top(b))
		emit_move(b, MOVE_SB);
}

void	ss(t_stack *a, t_stack *b)
{
	int	swapped_a;
	int	swapped_b;

	swapped_a = swap_top(a);
	swapped_b = swap_top(b);
	if (swapped_a || swapped_b)
		emit_move(a, MOVE_SS);
}
