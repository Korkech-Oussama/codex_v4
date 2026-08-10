/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okorkech <yourLogin@student.42.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/21 13:06:20 by okorkech          #+#    #+#             */
/*   Updated: 2026/07/21 13:21:57 by okorkech         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing/parser.h"

void	is_thread_ready(t_args *args)
{
	pthread_mutex_lock(&args->simulation_mutex);
	while (!args->threads_ready)
		pthread_cond_wait(&args->start_cond, &args->simulation_mutex);
	pthread_mutex_unlock(&args->simulation_mutex);
	return ;
}

void	*loner_routine(t_coder *coder)
{
	pthread_mutex_lock(&coder->left_dongle->dongle_mutex);
	output_behaviour(coder, "has taken a dongle\n");
	while (is_simulation_active(coder->args))
		custom_sleep_ms(1, coder->args);
	pthread_mutex_unlock(&coder->left_dongle->dongle_mutex);
	return (NULL);
}

void	*routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	is_thread_ready(coder->args);
	if (coder->args->nb_coders == 1)
		return (loner_routine(coder));
	while (is_simulation_active(coder->args))
	{
		if (coder->nb_compiles >= coder->args->nb_of_compiles)
			break ;
		compile(coder);
		debug(coder);
		refactor(coder);
	}
	return (NULL);
}
