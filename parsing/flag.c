/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flag.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alamtafe  <alamtafe@student.1337.ma >      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 09:31:45 by alamtafe          #+#    #+#             */
/*   Updated: 2026/11/28 09:31:45 by alamtafe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	check_is_flag(char *av)
{
	if (av[0] == '-' && av[1] == '-')
		return (1);
	return (0);
}

int	get_flag(char *av)
{
	if (ft_strcmp(av, "--simple") == 0)
		return (SIMPLE);
	else if (ft_strcmp(av, "--medium") == 0)
		return (MEDIUM);
	else if (ft_strcmp(av, "--complex") == 0)
		return (COMPLEX);
	else if (ft_strcmp(av, "--adaptive") == 0)
		return (ADAPTIVE);
	return (BAD_FLAG);
}
