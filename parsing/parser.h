/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okorkech <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/18 17:28:42 by okorkech          #+#    #+#             */
/*   Updated: 2026/08/10 18:17:30 by okorkech         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include <string.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <limits.h>
# include <stdint.h>
# include <pthread.h>
# include <sys/time.h>

typedef struct s_dongle t_dongle;

typedef struct coder
{
	int				nb_compiles;
	int				id;
	long long		arrivale_time;
	pthread_t		thread;
	long long		last_compile_time;
	t_dongle	*left_dongle;
	t_dongle	*right_dongle;
	pthread_mutex_t	coder_mutex;
	struct s_args	*args;
}	t_coder;

typedef struct s_queue
{
	t_coder			*waiters[2];
	pthread_mutex_t	queue_mutex;
	int				nb_waiters;
} t_queue;

typedef struct s_dongle
{
	pthread_mutex_t	dongle_mutex;
	long long		ready_at;
	t_queue			queue;
	pthread_cond_t	dongle_cond;
	pthread_mutex_t	meta_mutex;
}	t_dongle;



typedef struct s_args
{
	char			*scheduler; // 8 bytes
	int				nb_coders; // 4 bytes
	int				time_to_burnout;
	int				time_to_compile;
	int				time_to_debug;
	int				time_to_refactor;
	int				nb_of_compiles;
	int				dongle_cooldown;
	int				is_simulation_activ;
	int				threads_ready;
	long long		start_time;
	pthread_mutex_t	write_mutex;
	pthread_mutex_t	simulation_mutex;
	t_dongle		*dongles;
	pthread_cond_t	start_cond;
}	t_args;


// init
int			init_dongles(t_args *args);
void		initialise_args(char **av, t_args *args);
t_coder		*init_coders(t_args *args);
t_coder		*init_all(int ac, char **av, t_args *args);

//err handling
int			check_is_numeric(char *str);
int			check_overflow(char *str);
int			error_handling(int ac, char	**av);

//routine of each coder
void		*routine(void *arg);
void		is_thread_ready(t_args *args);

// behaviours
int			take_dongles(t_coder *coder);
void		release_dongles(t_coder *coder);
void		compile(t_coder *coder);
void		debug(t_coder *coder);
void		refactor(t_coder *coder);

//simulation
int			start_simulation(t_args *args, t_coder *coder_array);
int			stop_simulation(t_args *args, int burned_id);

// monitor
void		*monitor_routine(void *arg);

//priority queue functions
int			is_priority_coders(t_coder *coder1, t_coder *coder2);
int			wait_turn_on_dongle(t_dongle *d, t_coder *coder);
void		register_waiter(t_dongle *d, t_coder *coder);
void		unregister_waiter(t_dongle *d, t_coder *coder);

void		swap_coders(t_queue *queue, int index_a, int index_b);
void		heap_push(t_queue *queue, t_coder *new_coder);
void		heapify(t_queue *queue, int index);
t_coder		*heap_pop(t_queue *queue);


//utils
void		custom_sleep_ms(long long duration, t_args *args);
void		output_behaviour(t_coder *coder, char *behaviour);
int			is_simulation_active(t_args	*args);
long long	get_time_ms(void);
void	timespec_from_ms(long long ms, struct timespec *ts);

//cleanup
void		cleanup(t_coder *coders, t_args *args);

#endif
