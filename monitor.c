/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okorkech <yourLogin@student.42.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/21 13:06:20 by okorkech          #+#    #+#             */
/*   Updated: 2026/07/21 13:21:57 by okorkech         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing/parser.h"

int	monitor_helper(t_coder *coder, t_args *args, int *finished_coders)
{
	long long	burnout;

	pthread_mutex_lock(&coder->coder_mutex);
	if (coder->nb_compiles >= args->nb_of_compiles)
		(*finished_coders)++;
	else
	{
		burnout = get_time_ms() - coder->last_compile_time;
		if (burnout >= coder->args->time_to_burnout)
		{
			stop_simulation(coder->args, coder->id);
			pthread_mutex_unlock(&coder->coder_mutex);
			return (1);
		}
	}
	pthread_mutex_unlock(&coder->coder_mutex);
	return (0);
}

void	*monitor_routine(void *arg)
{
	t_coder		*coder_array;
	int			i;
	int			finished_coders;
	t_args		*args;

	coder_array = (void *)arg;
	is_thread_ready(coder_array[0].args);
	args = coder_array[0].args;
	while (1)
	{
		i = -1;
		finished_coders = 0;
		while (++i < args->nb_coders)
			if (monitor_helper(&coder_array[i], args, &finished_coders))
				return (NULL);
		if (finished_coders == args->nb_coders)
			return (stop_simulation(args, -1), NULL);
		custom_sleep_ms(5, args);
	}
	return (NULL);
}
