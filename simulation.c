/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okorkech <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/21 13:06:20 by okorkech          #+#    #+#             */
/*   Updated: 2026/08/10 17:36:35 by okorkech         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing/parser.h"

int	start_simulation(t_args *args, t_coder *coder_array)
{
	int	i;

	i = -1;
	while (++i < args->nb_coders)
	{
		if (pthread_create(&coder_array[i].thread, NULL,
				routine, &coder_array[i]) != 0)
		{
			fprintf(stderr, "Thread creation failed");
			return (1);
		}
	}
	pthread_mutex_lock(&args->simulation_mutex);
	args->start_time = get_time_ms();
	args->threads_ready = 1;
	i = -1;
	while (++i < args->nb_coders)
		coder_array[i].last_compile_time = args->start_time;
	pthread_mutex_unlock(&args->simulation_mutex);
	pthread_mutex_lock(&args->simulation_mutex);
	pthread_cond_broadcast(&args->start_cond);
	pthread_mutex_unlock(&args->simulation_mutex);
	return (0);
}

// int	stop_simulation(t_args *args, int burned_id)
// {
// 	pthread_mutex_lock(&args->simulation_mutex);
// 	if (!args->is_simulation_activ)
// 	{
// 		pthread_mutex_unlock(&args->simulation_mutex);
// 		return (0);
// 	}
// 	args->is_simulation_activ = 0;
// 	if (burned_id != -1)
// 	{
// 		pthread_mutex_lock(&args->write_mutex);
// 		fprintf(stdout, "%lld %d has burned out\n",
// 			get_time_ms() - args->start_time, burned_id);
// 		pthread_mutex_unlock(&args->write_mutex);
// 	}
// 	pthread_mutex_unlock(&args->simulation_mutex);
// 	return (0);
// }

int stop_simulation(t_args *args, int burned_id)
{
    int i;

    pthread_mutex_lock(&args->simulation_mutex);
    if (!args->is_simulation_activ)
    {
        pthread_mutex_unlock(&args->simulation_mutex);
        return (0);
    }
    args->is_simulation_activ = 0;
    if (burned_id != -1)
    {
        pthread_mutex_lock(&args->write_mutex);
        fprintf(stdout, "%lld %d has burned out\n",
            get_time_ms() - args->start_time, burned_id);
        pthread_mutex_unlock(&args->write_mutex);
    }
    pthread_mutex_unlock(&args->simulation_mutex);
    i = -1;
    while (++i < args->nb_coders)
    {
        pthread_mutex_lock(&args->dongles[i].meta_mutex);
        pthread_cond_broadcast(&args->dongles[i].dongle_cond);
        pthread_mutex_unlock(&args->dongles[i].meta_mutex);
    }
    return (0);
}

void	cleanup(t_coder *coders, t_args *args)
{
	int	i;

	i = -1;
	while (++i < args->nb_coders)
	{
		pthread_mutex_destroy(&args->dongles[i].dongle_mutex);
		pthread_cond_destroy(&args->dongles[i].dongle_cond);
		pthread_mutex_destroy(&args->dongles[i].meta_mutex);
		pthread_mutex_destroy(&coders[i].coder_mutex);
	}
	pthread_mutex_destroy(&args->write_mutex);
	pthread_mutex_destroy(&args->simulation_mutex);
	pthread_cond_destroy(&args->start_cond);
	free(args->dongles);
	free(coders);
}
