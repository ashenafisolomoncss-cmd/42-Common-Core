/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahailu <ahailu@student.42roma.it>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:07:44 by ahailu            #+#    #+#             */
/*   Updated: 2026/11/27 15:07:44 by ahailu           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_complex(t_stack *a, t_stack *b)
{
	int	bit;
	int	remaining;
	int	max_rank;

	if (a->size < 2)
		return ;
	assign_ranks(a);
	bit = 0;
	max_rank = a->size - 1;
	while ((max_rank >> bit) != 0)
	{
		remaining = a->size;
		while (remaining-- > 0)
		{
			if (((a->top->rank >> bit) & 1) == 0)
				pb(a, b);
			else
				ra(a);
		}
		while (b->size > 0)
			pa(a, b);
		bit++;
	}
}
