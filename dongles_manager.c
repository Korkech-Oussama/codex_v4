/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles_manager.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okorkech <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/21 13:06:20 by okorkech          #+#    #+#             */
/*   Updated: 2026/08/10 18:16:41 by okorkech         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing/parser.h"


void	timespec_from_ms(long long ms, struct timespec *ts)
{
	ts->tv_sec = ms / 1000;
	ts->tv_nsec = (ms % 1000) * 1000000;
}

static t_coder  *best_waiter(t_dongle *d)
{
    if (d->queue.nb_waiters == 0)
        return (NULL);
    return (d->queue.waiters[0]);
}

void    register_waiter(t_dongle *d, t_coder *coder)
{
    int i;

    pthread_mutex_lock(&d->meta_mutex);
    
    // Guard: Do not register if already present in the queue
    i = 0;
    while (i < d->queue.nb_waiters)
    {
        if (d->queue.waiters[i] == coder)
        {
            pthread_mutex_unlock(&d->meta_mutex);
            return;
        }
        i++;
    }

    if (d->queue.nb_waiters >= 2)
    {
        write(2, "codexion: fatal: dongle waiter overflow\n", 41);
        pthread_mutex_unlock(&d->meta_mutex);
        abort();
    }
    heap_push(&d->queue, coder);
    pthread_mutex_unlock(&d->meta_mutex);
}

void    unregister_waiter(t_dongle *d, t_coder *coder)
{
    int i;

    pthread_mutex_lock(&d->meta_mutex);
    if (d->queue.nb_waiters > 0 && d->queue.waiters[0] == coder)
        heap_pop(&d->queue);
    else
    {
        i = 0;
        while (i < d->queue.nb_waiters && d->queue.waiters[i] != coder)
            i++;
        if (i < d->queue.nb_waiters)
        {
            d->queue.waiters[i] = d->queue.waiters[d->queue.nb_waiters - 1];
            d->queue.nb_waiters--;
            if (i < d->queue.nb_waiters)
                heapify(&d->queue, i);
        }
    }
    pthread_cond_signal(&d->dongle_cond);
    pthread_mutex_unlock(&d->meta_mutex);
}

int wait_turn_on_dongle(t_dongle *d, t_coder *coder)
{
    struct timespec ts;
    long long       ready_at;
    int             eligible;

    register_waiter(d, coder);
    while (is_simulation_active(coder->args))
    {
        pthread_mutex_lock(&d->meta_mutex);
        if (!is_simulation_active(coder->args))
        {
            pthread_mutex_unlock(&d->meta_mutex);
            break;
        }
        eligible = (best_waiter(d) == coder && get_time_ms() >= d->ready_at);
        if (eligible)
        {
            pthread_mutex_unlock(&d->meta_mutex);
            break;
        }
        ready_at = d->ready_at;
        if (get_time_ms() < ready_at)
        {
            pthread_mutex_lock(&coder->args->simulation_mutex);
            if (!coder->args->is_simulation_activ)
            {
                pthread_mutex_unlock(&coder->args->simulation_mutex);
                return (0); // Or however you exit cleanly
            }
            pthread_mutex_unlock(&coder->args->simulation_mutex);
            timespec_from_ms(ready_at, &ts);
            pthread_cond_timedwait(&d->dongle_cond, &d->meta_mutex, &ts);
        }
        else
            pthread_cond_wait(&d->dongle_cond, &d->meta_mutex);
        pthread_mutex_unlock(&d->meta_mutex);
    }
    eligible = is_simulation_active(coder->args);
    unregister_waiter(d, coder);
    return (eligible);
}


