/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahailu <ahailu@student.42roma.it>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:07:44 by ahailu            #+#    #+#             */
/*   Updated: 2026/11/27 15:07:44 by ahailu           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stddef.h>

static int	rotate(t_stack *stack)
{
	t_node	*first;
	t_node	*last;

	if (stack->size < 2)
		return (0);
	first = stack->top;
	stack->top = first->next;
	last = stack->top;
	while (last->next != NULL)
		last = last->next;
	last->next = first;
	first->next = NULL;
	return (1);
}

void	ra(t_stack *a)
{
	if (rotate(a))
		emit_move(a, MOVE_RA);
}

void	rb(t_stack *b)
{
	if (rotate(b))
		emit_move(b, MOVE_RB);
}

void	rr(t_stack *a, t_stack *b)
{
	int	rotated_a;
	int	rotated_b;

	rotated_a = rotate(a);
	rotated_b = rotate(b);
	if (rotated_a || rotated_b)
		emit_move(a, MOVE_RR);
}
