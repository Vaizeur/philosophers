/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_monitor.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vaiz <vaiz@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 14:49:18 by odanyliu          #+#    #+#             */
/*   Updated: 2026/02/19 21:14:00 by vaiz             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	*eat_monitor(void *arg)
{
	int		i;
	int		count;
	t_data	*data;

	data = (t_data *)arg;
	count = 0;
	while (count < data->config.number)
	{
		sem_wait(data->semaphores.sem_check_eat);
		sem_wait(data->semaphores.sem_stop);
		if (data->end_simulation)
		{
			sem_post(data->semaphores.sem_stop);
			return (NULL);
		}
		sem_post(data->semaphores.sem_stop);
		count++;
	}
	i = 0;
	while (i < data->config.number)
	{
		kill(data->pids_list[i], SIGKILL);
		i++;
	}
	return (NULL);
}

void	*death_monitor(void *arg)
{
	t_philo	*philo;

	philo = arg;
	while (1)
	{
		sem_wait(philo->data->semaphores.sem_philo_check[philo->id]);
		if (get_time_ms() > philo->deadline_to_eat)
		{
			philo_print(philo, DIE);
			philo->end = 1;
			sem_post(philo->data->semaphores.sem_philo_check[philo->id]);
			sem_post(philo->data->semaphores.sem_forks);
			sem_post(philo->data->semaphores.sem_forks);
			break ;
		}
		sem_post(philo->data->semaphores.sem_philo_check[philo->id]);
		usleep(1000);
	}
	return (NULL);
}

void	start_philo(t_philo *philo)
{
	if (philo->data->config.number == 1)
	{
		philo_print(philo, FORK);
		usleep((philo->data->config.time_to_die + 2) * 1000);
		return ;
	}
	if (philo->id % 2 == 1)
		usleep(1000);
	while (!need_stop(philo))
	{
		if (philo_take_forks(philo))
			break ;
		if (philo_eat_spaghetti(philo))
			break ;
		if (philo_sleep(philo))
			break ;
		if (philo_thinks(philo))
			break ;
	}
}
