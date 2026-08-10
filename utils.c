/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okorkech <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/21 13:05:24 by okorkech          #+#    #+#             */
/*   Updated: 2026/08/05 00:05:15 by okorkech         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing/parser.h"

long long	get_time_ms(void)
{
	struct timeval	time;

	if (gettimeofday(&time, NULL))
		return (0);
	return ((time.tv_sec * 1000) + (time.tv_usec / 1000));
}

int	is_simulation_active(t_args	*args)
{
	int	check;

	pthread_mutex_lock(&args->simulation_mutex);
	check = args->is_simulation_activ;
	pthread_mutex_unlock(&args->simulation_mutex);
	return (check);
}

void	custom_sleep_ms(long long duration, t_args *args)
{
	long long	start;

	start = get_time_ms();
	if (start == 0)
		return ;
	while (is_simulation_active(args))
	{
		if (get_time_ms() - start >= duration)
			break ;
		usleep(100);
	}
}

void	output_behaviour(t_coder *coder, char *behaviour)
{
	pthread_mutex_lock(&coder->args->write_mutex);
	if (coder->args->is_simulation_activ)
	{
		fprintf(stdout, "%lld %d %s",
			get_time_ms() - coder->args->start_time, coder->id, behaviour);
	}
	pthread_mutex_unlock(&coder->args->write_mutex);
}
