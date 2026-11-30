/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alamtafe  <alamtafe@student.1337.ma >      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 22:43:03 by alamtafe          #+#    #+#             */
/*   Updated: 2026/11/25 19:10:52 by alamtafe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_three(t_stacks *stacks, t_bench *bench)
{
	int	a;
	int	b;
	int	c;

	a = stacks->a->value;
	b = stacks->a->next->value;
	c = stacks->a->next->next->value;
	if (a > b && a > c)
		ra(&stacks->a, bench, 1);
	else if (b > a && b > c)
		rra(&stacks->a, bench, 1);
	if (stacks->a->value > stacks->a->next->value)
		sa(&stacks->a, bench, 1);
	return ;
}

void	sort_small(t_stacks *stacks, t_bench *bench, int size)
{
	int	min;
	int	pushed;

	pushed = 0;
	while (size > 3)
	{
		min = find_min(stacks->a);
		mov_min_to_top(&stacks->a, min, size, bench);
		pb(&stacks->b, &stacks->a, bench, 1);
		size--;
		pushed++;
	}
	sort_three(stacks, bench);
	while (pushed-- > 0)
		pa(&stacks->a, &stacks->b, bench, 1);
}

int	check_size(t_stacks *stacks, t_bench *bench)
{
	int	size;

	size = lst_size(stacks->a);
	if (size == 2)
		sa(&stacks->a, bench, 1);
	else if (size == 3)
	{
		sort_three(stacks, bench);
		return (1);
	}
	else if (size <= 5)
	{
		sort_small(stacks, bench, size);
		return (1);
	}
	return (0);
}

void	adaptive(t_stacks *stacks, t_bench *bench)
{
	bench->disorder = compute_disorder(stacks->a);
	if (bench->disorder < 0.2)
	{
		selction_sort(stacks, bench);
		bench->strategy = "adaptive O(n^2)";
	}
	else if (bench->disorder >= 0.2 && bench->disorder < 0.5)
	{
		chunk_sort(stacks, bench);
		bench->strategy = "adaptive O(n√n)";
	}
	else
	{
		radix_sort(stacks, bench);
		bench->strategy = "adaptive O(n log n)";
	}
	return ;
}
