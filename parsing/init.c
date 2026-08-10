/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okorkech <yourLogin@student.42.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/21 13:06:20 by okorkech          #+#    #+#             */
/*   Updated: 2026/07/21 13:21:57 by okorkech         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

void	initialise_args(char **av, t_args *args)
{
	args->nb_coders = atoi(av[1]);
	args->time_to_burnout = atoi(av[2]);
	args->time_to_compile = atoi(av[3]);
	args->time_to_debug = atoi(av[4]);
	args->time_to_refactor = atoi(av[5]);
	args->nb_of_compiles = atoi(av[6]);
	args->dongle_cooldown = atoi(av[7]);
	args->scheduler = av[8];
	pthread_mutex_init(&args->write_mutex, NULL);
	pthread_mutex_init(&args->simulation_mutex, NULL);
	pthread_cond_init(&args->start_cond, NULL);
	args->is_simulation_activ = 1;
	args->start_time = 0;
	args->threads_ready = 0;
}

int	init_dongles(t_args *args)
{
	int	i;

	i = -1;
	if ((unsigned long)args->nb_coders > SIZE_MAX / sizeof(t_dongle))
		return (0);
	args->dongles = malloc(sizeof(t_dongle) * args->nb_coders);
	if (!args->dongles)
		return (0);
	memset(args->dongles, 0, sizeof(t_dongle) * args->nb_coders);
	while (++i < args->nb_coders)
	{
		pthread_mutex_init(&args->dongles[i].dongle_mutex, NULL);
		args->dongles[i].ready_at = 0;
		pthread_cond_init(&args->dongles[i].dongle_cond, NULL);
		pthread_mutex_init(&args->dongles[i].meta_mutex, NULL);
	}
	return (1);
}

t_coder	*init_coders(t_args *args)
{
	int		i;
	t_coder	*coder_array;

	i = -1;
	if ((unsigned long)args->nb_coders > SIZE_MAX / sizeof(t_coder))
		return (NULL);
	coder_array = malloc(sizeof(t_coder) * args->nb_coders);
	if (!coder_array)
		return (NULL);
	while (++i < args->nb_coders)
	{
		coder_array[i].id = i + 1;
		coder_array[i].nb_compiles = 0;
		pthread_mutex_init(&coder_array[i].coder_mutex, NULL);
		coder_array[i].args = args;
		coder_array[i].last_compile_time = 0;
		coder_array[i].left_dongle = &args->dongles[i];
		coder_array[i].right_dongle = &args->dongles[(i + 1) % args->nb_coders];
	}
	return (coder_array);
}

// int	init_queue(t_queue *queue, t_args *args)
// {
// 	queue->array = malloc(sizeof(t_coder *) * args->nb_coders);
// 	if (!queue->array)
// 		return (0);
// 	queue->curr_size = 0;
// 	pthread_mutex_init(&queue->queue_mutex, NULL);
// 	return (1);
// }

t_coder	*init_all(int ac, char **av, t_args *args)
{
	t_coder	*coder_array;

	if (!error_handling(ac, av))
		return (fprintf(stderr, "Parsing Error\n"), NULL);
	else
		initialise_args(av, args);
	if (!init_dongles(args))
		return (fprintf(stderr, "Error while initialising dongles\n"), NULL);
	// if (!init_queue(&args->waiting_queue, args))
	// 	return (fprintf(stderr, "Error while initialising the queue\n"), NULL);
	coder_array = init_coders(args);
	if (!coder_array)
		return (fprintf(stderr, "Error while initialising coder\n"), NULL);
	return (coder_array);
}
