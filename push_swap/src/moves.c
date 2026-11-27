/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moves.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahailu <ahailu@student.42roma.it>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:07:44 by ahailu            #+#    #+#             */
/*   Updated: 2026/11/27 15:07:44 by ahailu           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <unistd.h>

static const char	*move_line(t_move move)
{
	const char	*lines;

	lines = "sa\n\0sb\n\0ss\n\0pa\n\0pb\n\0ra\n\0rb\n\0rr\n\0rra\nrrb\nrrr\n";
	return (lines + move * 4);
}

void	moves_init(t_moves *moves)
{
	int	i;

	moves->total = 0;
	i = 0;
	while (i < MOVE_COUNT)
	{
		moves->counts[i] = 0;
		i++;
	}
}

void	emit_move(const t_stack *stack, t_move move)
{
	size_t	length;

	length = 3;
	if (move >= MOVE_RRA)
		length = 4;
	if (write(1, move_line(move), length) == (ssize_t)length && stack->moves)
	{
		stack->moves->total++;
		stack->moves->counts[move]++;
	}
}

void	write_move_name(int fd, t_move move)
{
	size_t	length;

	length = 2;
	if (move >= MOVE_RRA)
		length = 3;
	write(fd, move_line(move), length);
}
