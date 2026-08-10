/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   behaviour.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okorkech <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/21 13:06:20 by okorkech          #+#    #+#             */
/*   Updated: 2026/08/10 18:23:27 by okorkech         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing/parser.h"

void	compile(t_coder *coder)
{
	if (!take_dongles(coder))
		return ;
	pthread_mutex_lock(&coder->coder_mutex);
	coder->last_compile_time = get_time_ms();
	output_behaviour(coder, "is compiling\n");
	pthread_mutex_unlock(&coder->coder_mutex);
	custom_sleep_ms(coder->args->time_to_compile, coder->args);
	pthread_mutex_lock(&coder->coder_mutex);
	coder->nb_compiles++;
	pthread_mutex_unlock(&coder->coder_mutex);
	release_dongles(coder);
}

void	debug(t_coder *coder)
{
	output_behaviour(coder, "is debugging\n");
	custom_sleep_ms(coder->args->time_to_debug, coder->args);
}

void	refactor(t_coder *coder)
{
	output_behaviour(coder, "is refactoring\n");
	custom_sleep_ms(coder->args->time_to_refactor, coder->args);
}


int enforce_cooldown(t_dongle *d, t_coder *coder)
{
    struct timespec ts;

    pthread_mutex_lock(&d->meta_mutex);
    while (get_time_ms() < d->ready_at)
    {
        pthread_mutex_lock(&coder->args->simulation_mutex);
        if (!coder->args->is_simulation_activ)
        {
            pthread_mutex_unlock(&coder->args->simulation_mutex);
            pthread_mutex_unlock(&d->meta_mutex);
            return (0);
        }
        pthread_mutex_unlock(&coder->args->simulation_mutex);
        timespec_from_ms(d->ready_at, &ts);
        pthread_cond_timedwait(&d->dongle_cond, &d->meta_mutex, &ts);
    }
    d->ready_at = get_time_ms() + 86400000LL;
    pthread_mutex_unlock(&d->meta_mutex);
    return (1);
}

int acquire_one_dongle(t_dongle *d, t_coder *coder)
{
    if (!wait_turn_on_dongle(d, coder))
        return (0);
    pthread_mutex_lock(&d->dongle_mutex);
    if (!enforce_cooldown(d, coder))
    {
        pthread_mutex_unlock(&d->dongle_mutex);
        return (0);
    }
    output_behaviour(coder, "has taken a dongle\n");
    return (1);
}

int take_dongles(t_coder *coder)
{
    t_dongle    *first;
    t_dongle    *second;

    coder->arrivale_time = get_time_ms();
    first = coder->left_dongle;
    second = coder->right_dongle;
    if (coder->id % 2 != 0)
    {
        first = coder->right_dongle;
        second = coder->left_dongle;
    }
    if (!acquire_one_dongle(first, coder))
        return (0);
    if (!acquire_one_dongle(second, coder))
    {
        pthread_mutex_unlock(&first->dongle_mutex);
        pthread_mutex_lock(&first->meta_mutex);
        first->ready_at = get_time_ms();
        pthread_cond_broadcast(&first->dongle_cond);
        pthread_mutex_unlock(&first->meta_mutex);
        return (0);
    }
    return (1);
}
void	release_dongles(t_coder *coder)
{
	long long	ready_at;

	ready_at = get_time_ms() + coder->args->dongle_cooldown;
	pthread_mutex_lock(&coder->left_dongle->meta_mutex);
	coder->left_dongle->ready_at = ready_at;
	pthread_mutex_unlock(&coder->left_dongle->dongle_mutex);
	pthread_cond_broadcast(&coder->left_dongle->dongle_cond);
	pthread_mutex_unlock(&coder->left_dongle->meta_mutex);
	pthread_mutex_lock(&coder->right_dongle->meta_mutex);
	coder->right_dongle->ready_at = ready_at;
	pthread_mutex_unlock(&coder->right_dongle->dongle_mutex);
	pthread_cond_broadcast(&coder->right_dongle->dongle_cond);
	pthread_mutex_unlock(&coder->right_dongle->meta_mutex);
}

