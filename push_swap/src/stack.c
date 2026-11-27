/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahailu <ahailu@student.42roma.it>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:07:44 by ahailu            #+#    #+#             */
/*   Updated: 2026/11/27 15:07:44 by ahailu           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdlib.h>

void	stack_init(t_stack *stack)
{
	stack->top = NULL;
	stack->size = 0;
	stack->moves = NULL;
}

int	stack_append(t_stack *stack, int number)
{
	t_node	*node;
	t_node	*last;

	node = malloc(sizeof(*node));
	if (node == NULL)
		return (0);
	node->value = number;
	node->rank = 0;
	node->next = NULL;
	if (stack->top == NULL)
		stack->top = node;
	else
	{
		last = stack->top;
		while (last->next != NULL)
			last = last->next;
		last->next = node;
	}
	stack->size++;
	return (1);
}

void	stack_clear(t_stack *stack)
{
	t_node	*current;
	t_node	*next;

	current = stack->top;
	while (current != NULL)
	{
		next = current->next;
		free(current);
		current = next;
	}
	stack_init(stack);
}

int	stack_contains(const t_stack *stack, int number)
{
	const t_node	*current;

	current = stack->top;
	while (current != NULL)
	{
		if (current->value == number)
			return (1);
		current = current->next;
	}
	return (0);
}
