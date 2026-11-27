/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahailu <ahailu@student.42roma.it>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:07:44 by ahailu            #+#    #+#             */
/*   Updated: 2026/11/27 15:07:44 by ahailu           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stddef.h>

double	compute_disorder(const t_stack *a)
{
	const t_node	*first;
	const t_node	*second;
	long long		pairs;
	long long		mistakes;

	pairs = 0;
	mistakes = 0;
	first = a->top;
	while (first != NULL)
	{
		second = first->next;
		while (second != NULL)
		{
			pairs++;
			if (first->value > second->value)
				mistakes++;
			second = second->next;
		}
		first = first->next;
	}
	if (pairs == 0)
		return (0.0);
	return ((double)mistakes / pairs);
}
