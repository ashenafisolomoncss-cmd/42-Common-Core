/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rank.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahailu <ahailu@student.42roma.it>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:07:44 by ahailu            #+#    #+#             */
/*   Updated: 2026/11/27 15:07:44 by ahailu           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stddef.h>

void	assign_ranks(t_stack *stack)
{
	t_node			*node;
	const t_node	*other;

	node = stack->top;
	while (node != NULL)
	{
		node->rank = 0;
		other = stack->top;
		while (other != NULL)
		{
			if (other->value < node->value)
				node->rank++;
			other = other->next;
		}
		node = node->next;
	}
}
