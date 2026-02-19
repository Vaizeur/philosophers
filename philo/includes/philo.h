/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odanyliu <odanyliu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 08:54:43 by odanyliu          #+#    #+#             */
/*   Updated: 2026/02/18 15:30:11 by odanyliu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H
# include <limits.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

typedef enum e_message
{
	EAT,
	SLEEP,
	THINKS,
	FORK,
	DIE,
}					t_message;

typedef struct s_data
{
	pthread_mutex_t	check_end;
	pthread_mutex_t	check_eat;
	pthread_mutex_t	check_print;
	int				end;
	int				number;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				require_eat;
	int				*logs;
	long			started;
}					t_data;

typedef struct s_philo
{
	int				id;
	pthread_t		thread;
	pthread_mutex_t	*self;
	pthread_mutex_t	*neighbor;
	t_data			*data;
	long			eat;
	long			deadline_to_eat;
}					t_philo;

/*--------------------------------FT_INIT.C---------------------------------*/

void				init_philo(t_philo *philo, pthread_mutex_t *forks,
						int index, t_data *data);

int					init_data(t_data *data, t_philo **philo, int **logs,
						pthread_mutex_t **forks);

int					init_mutexes_and_logs(t_data *data, int *logs,
						pthread_mutex_t *forks);

/*--------------------------------FT_PARSING.C------------------------------*/

int					parse(int argc, char **argv, t_data *data);

/*--------------------------------FT_PHILO_UTILS.C--------------------------*/

void				philo_print(t_philo *philo, t_message type);
int					checker_and_die(t_philo *philo);
void				set_simulation_end(t_philo *philo);
void				check_logs(t_data *data);
void				precise_sleep(t_philo *philo);

/*--------------------------------FT_PHILO.C--------------------------------*/

int					philo_take_forks(t_philo *philo);
void				handle_eat(t_philo *philo);
void				philo_eat_spaghetti(t_philo *philo);
void				philo_sleep(t_philo *philo);
void				*start_simulation(void *arg);

/*--------------------------------FT_UTILS.C--------------------------------*/

int					ft_isspace(char c);
int					ft_isdigit(char c);
long				get_time_ms(void);
void				*ft_calloc(size_t nmemb, size_t size);

#endif