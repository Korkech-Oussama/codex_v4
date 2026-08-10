/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   err_handling.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okorkech <yourLogin@student.42.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/21 13:06:20 by okorkech          #+#    #+#             */
/*   Updated: 2026/07/21 13:21:57 by okorkech         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

int	error_handling(int ac, char	**av)
{
	int	val;

	if (ac != 9)
	{
		fprintf(stderr, "Usage: ./codexion [nb_coders] [burnout] [compile] "
			"[debug] [refactor] [nb_compiles] [cooldown] [fifo/edf]\n");
		return (0);
	}
	--ac;
	if (strcmp(av[ac], "edf") != 0 && strcmp(av[ac], "fifo") != 0)
		return (fprintf(stderr, "the scheduler must be "
				"strictly \"fifo\" or \"edf\" \n"), 0);
	while (--ac > 0)
	{
		if (!check_is_numeric(av[ac]) || !check_overflow(av[ac]))
			return (fprintf(stderr, "Argument must be an integer\n"), 0);
		val = atoi(av[ac]);
		if (ac == 1 && val <= 0)
			return (fprintf(stderr, "nb_coders must be greater than 0\n"), 0);
		else if (ac > 1 && val < 0)
			return (fprintf(stderr, "arguments 2 to 7 must"
					"be strictly positive integers\n"), 0);
	}
	return (1);
}
