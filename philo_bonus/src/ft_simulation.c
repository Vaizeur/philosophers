/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_simulation.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odanyliu <odanyliu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 18:49:50 by odanyliu          #+#    #+#             */
/*   Updated: 2026/02/18 15:43:56 by odanyliu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

int	need_stop(t_philo *philo)
{
	sem_wait(philo->data->semaphores.sem_philo_check[philo->id]);
	if (philo->end)
	{
		sem_post(philo->data->semaphores.sem_philo_check[philo->id]);
		return (1);
	}
	sem_post(philo->data->semaphores.sem_philo_check[philo->id]);
	return (0);
}

static void	child_process(t_philo *philo)
{
	pthread_t	monitor;

	philo->deadline_to_eat = philo->data->started_timestamp
		+ philo->data->config.time_to_die;
	if (pthread_create(&monitor, NULL, death_monitor, philo) != 0)
	{
		unset_all_semaphores(philo->data, 0);
		free(philo->data->pids_list);
		free(philo->data->ptr);
		exit(1);
	}
	start_philo(philo);
	pthread_join(monitor, NULL);
	unset_all_semaphores(philo->data, 0);
	free(philo->data->pids_list);
	free(philo->data->ptr);
	exit(1);
}

static int	spawn_philo(t_data *data, t_philo *philo)
{
	int	i;

	i = 0;
	while (i < data->config.number)
	{
		set_default_data_philo(&philo[i], i, data);
		data->pids_list[i] = fork();
		if (data->pids_list[i] < 0)
			return (fork_error(data, philo, i));
		if (data->pids_list[i] == 0)
			child_process(&philo[i]);
		i++;
	}
	return (0);
}

int	start_simulation(t_data *data)
{
	t_philo		*philo;
	pthread_t	monitor;
	int			has_monitor;

	has_monitor = 0;
	if (init_data(data, &philo))
		return (1);
	data->started_timestamp = get_time_ms();
	if (data->config.require_eat > 0)
	{
		if (pthread_create(&monitor, NULL, eat_monitor, data) != 0)
			return (free(philo), 1);
		has_monitor = 1;
	}
	if (spawn_philo(data, philo))
		return (free(philo), 1);
	wait_all(data, philo, has_monitor, monitor);
	return (0);
}
