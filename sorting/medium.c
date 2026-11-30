/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alamtafe  <alamtafe@student.1337.ma >      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 21:15:28 by alamtafe          #+#    #+#             */
/*   Updated: 2026/11/21 20:53:10 by alamtafe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	calculate_chunk(t_stack *stack, int *chunks, int *chunk_size,
		int *remiander)
{
	int	size;

	size = lst_size(stack);
	if (size == 100)
		*chunks = 5;
	else if (size == 500)
		*chunks = 10;
	else
		*chunks = find_sqrt(size);
	*chunk_size = size / *chunks;
	*remiander = size % *chunks;
	return ;
}

void	back_to_a(t_stacks *stacks, int max, t_bench *bench)
{
	int	run_sa;

	run_sa = 0;
	while (stacks->b)
	{
		mov_max_to_top_index(stacks, max, &run_sa, bench);
		pa(&stacks->a, &stacks->b, bench, 1);
		if (run_sa)
		{
			sa(&stacks->a, bench, 1);
			run_sa = 0;
			max--;
		}
		max--;
	}
}

void	rotate_to_chunk(t_stacks *stacks, int *run_rr, t_bench *bench)
{
	if (*run_rr)
	{
		rr(&stacks->a, &stacks->b, bench, 1);
		*run_rr = 0;
	}
	else
		ra(&stacks->a, bench, 1);
	return ;
}

void	push_chunks(t_stacks *stacks, int chunk_size, int *min_max,
		t_bench *bench)
{
	int	mid;
	int	j;
	int	run_rr;

	j = 0;
	mid = (min_max[0] + min_max[1]) / 2;
	run_rr = 0;
	while (j < chunk_size && stacks->a)
	{
		if (stacks->a->index >= min_max[0] && stacks->a->index <= min_max[1])
		{
			if (run_rr)
			{
				rb(&stacks->b, bench, 1);
				run_rr = 0;
			}
			pb(&stacks->b, &stacks->a, bench, 1);
			if (stacks->b->index <= mid)
				run_rr = 1;
			j++;
		}
		else
			rotate_to_chunk(stacks, &run_rr, bench);
	}
	return ;
}

void	chunk_sort(t_stacks *stacks, t_bench *bench)
{
	int	chunks;
	int	chunk_size;
	int	remiander;
	int	min_max[2];

	if (is_sorted(stacks->a) || check_size(stacks, bench))
		return ;
	calculate_chunk(stacks->a, &chunks, &chunk_size, &remiander);
	min_max[0] = 0;
	min_max[1] = chunk_size - 1;
	while (chunks > 0)
	{
		push_chunks(stacks, chunk_size, min_max, bench);
		chunks--;
		if (chunks - 1 == 0)
			chunk_size += remiander;
		if (chunks != 0)
		{
			min_max[0] = min_max[1] + 1;
			min_max[1] += chunk_size;
		}
	}
	back_to_a(stacks, min_max[1], bench);
	return ;
}
