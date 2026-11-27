/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahailu <ahailu@student.42roma.it>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:07:44 by ahailu            #+#    #+#             */
/*   Updated: 2026/11/27 15:07:44 by ahailu           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stddef.h>

static int	reverse_rotate(t_stack *stack)
{
	t_node	*previous;
	t_node	*last;

	if (stack->size < 2)
		return (0);
	previous = stack->top;
	while (previous->next->next != NULL)
		previous = previous->next;
	last = previous->next;
	previous->next = NULL;
	last->next = stack->top;
	stack->top = last;
	return (1);
}

void	rra(t_stack *a)
{
	if (reverse_rotate(a))
		emit_move(a, MOVE_RRA);
}

void	rrb(t_stack *b)
{
	if (reverse_rotate(b))
		emit_move(b, MOVE_RRB);
}

void	rrr(t_stack *a, t_stack *b)
{
	int	rotated_a;
	int	rotated_b;

	rotated_a = reverse_rotate(a);
	rotated_b = reverse_rotate(b);
	if (rotated_a || rotated_b)
		emit_move(a, MOVE_RRR);
}
