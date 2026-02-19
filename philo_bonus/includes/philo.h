/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odanyliu <odanyliu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 14:06:47 by odanyliu          #+#    #+#             */
/*   Updated: 2026/02/18 11:23:34 by odanyliu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H
# include <fcntl.h>
# include <limits.h>
# include <pthread.h>
# include <semaphore.h>
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <sys/wait.h>
# include <unistd.h>

typedef enum e_message
{
	EAT,
	SLEEP,
	THINKS,
	FORK,
	DIE,
}				t_message;

typedef struct s_sem
{
	sem_t		*sem_forks;
	sem_t		*sem_check_print;
	sem_t		*sem_check_eat;
	sem_t		*sem_stop;
	sem_t		**sem_philo_check;
	sem_t		*sem_check_forks;
}				t_sem;

typedef struct s_config
{
	int			number;
	int			time_to_die;
	int			time_to_eat;
	int			time_to_sleep;
	int			require_eat;
}				t_config;

typedef struct s_data
{
	t_config	config;
	t_sem		semaphores;
	pid_t		*pids_list;
	int			end_simulation;
	long		started_timestamp;
	void		*ptr;
}				t_data;

typedef struct s_philo
{
	int			id;
	int			end;
	int			eat_count;
	long		deadline_to_eat;
	t_data		*data;
}				t_philo;

/*-------------------------------FT_HANDLER.C------------------------------*/

void			*eat_monitor(void *arg);
void			*death_monitor(void *arg);
void			start_philo(t_philo *philo);

/*-------------------------------FT_INIT.C---------------------------------*/

void			set_default_data_philo(t_philo *philo, int index, t_data *data);
int				init_data(t_data *data, t_philo **philo_list);

/*-------------------------------FT_ITOA.C---------------------------------*/

char			*ft_itoa(int n);

/*-------------------------------FT_LIBS.C---------------------------------*/

int				ft_isspace(char c);
int				ft_isdigit(char c);
void			*ft_calloc(size_t nmemb, size_t size);
int				ft_strcpy(char *dest, char *src);
int				ft_strlen(char *s);

/*-------------------------------FT_PARSING.C------------------------------*/

int				parse(int argc, char **argv, t_data *data);

/*-------------------------------FT_PHILO.C--------------------------------*/

int				philo_sleep(t_philo *philo);
int				philo_thinks(t_philo *philo);
int				philo_eat_spaghetti(t_philo *philo);
int				philo_take_forks(t_philo *philo);

/*-------------------------------FT_SEM.C----------------------------------*/

void			unset_all_semaphores(t_data *data, int unlink);
int				init_all_semaphores(t_data *data);

/*-------------------------------FT_SIMULATION.C---------------------------*/

int				start_simulation(t_data *data);
int				need_stop(t_philo *philo);

/*-------------------------------FT_UTILS.C--------------------------------*/

long			get_time_ms(void);
void			philo_print(t_philo *philo, t_message type);
char			*get_sem_name(int id);
void			wait_all(t_data *data, t_philo *philo_list, int has_monitor,
					pthread_t monitor);
int				fork_error(t_data *data, t_philo *philo, int created);
#endif