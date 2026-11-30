/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_stack.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alamtafe  <alamtafe@student.1337.ma >      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 17:46:14 by alamtafe          #+#    #+#             */
/*   Updated: 2026/11/30 15:32:40 by alamtafe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_stack(t_stacks *stacks, t_bench *bench, int strategy)
{
	bench->disorder = compute_disorder(stacks->a);
	if (strategy == SIMPLE)
	{
		selction_sort(stacks, bench);
		bench->strategy = "Simple O(n^2)";
	}
	else if (strategy == MEDIUM)
	{
		chunk_sort(stacks, bench);
		bench->strategy = "Medium O(n√n)";
	}
	else if (strategy == COMPLEX)
	{
		radix_sort(stacks, bench);
		bench->strategy = "Complex O(n log n)";
	}
	else
		adaptive(stacks, bench);
}
