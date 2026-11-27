/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahailu <ahailu@student.42roma.it>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:07:44 by ahailu            #+#    #+#             */
/*   Updated: 2026/11/27 15:07:44 by ahailu           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stddef.h>

static int	push_top(t_stack *from, t_stack *to)
{
	t_node	*node;

	if (from->top == NULL)
		return (0);
	node = from->top;
	from->top = node->next;
	node->next = to->top;
	to->top = node;
	from->size--;
	to->size++;
	return (1);
}

void	pa(t_stack *a, t_stack *b)
{
	if (push_top(b, a))
		emit_move(a, MOVE_PA);
}

void	pb(t_stack *a, t_stack *b)
{
	if (push_top(a, b))
		emit_move(a, MOVE_PB);
}
