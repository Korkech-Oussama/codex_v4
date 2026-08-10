/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okorkech <yourLogin@student.42.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/21 13:06:20 by okorkech          #+#    #+#             */
/*   Updated: 2026/07/21 13:21:57 by okorkech         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing/parser.h"

int	main(int ac, char **av)
{
	t_coder		*coders;
	t_args		args;
	int			i;
	pthread_t	monitor;

	coders = init_all(ac, av, &args);
	if (!coders)
		return (1);
	start_simulation(&args, coders);
	if (pthread_create(&monitor, NULL, monitor_routine, coders) != 0)
		return (fprintf(stderr, "failed to create monitor thread\n"), 1);
	i = -1;
	while (++i < coders->args->nb_coders)
	{
		if (pthread_join(coders[i].thread, NULL) != 0)
			return (fprintf(stderr, "Error while joining thread\n"), 1);
	}
	pthread_join(monitor, NULL);
	cleanup(coders, &args);
	return (0);
}
