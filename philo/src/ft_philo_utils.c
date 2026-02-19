/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_philo_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odanyliu <odanyliu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 11:33:59 by odanyliu          #+#    #+#             */
/*   Updated: 2026/02/18 14:53:09 by odanyliu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	philo_print(t_philo *philo, t_message type)
{
	long	time;

	time = get_time_ms() - philo->data->started;
	pthread_mutex_lock(&philo->data->check_print);
	if (type == EAT)
		printf("%lu %d is eating\n", time, philo->id + 1);
	if (type == DIE)
		printf("%lu %d is die\n", time, philo->id + 1);
	if (type == FORK)
		printf("%lu %d has taken a fork\n", time, philo->id + 1);
	if (type == THINKS)
		printf("%lu %d is thinking\n", time, philo->id + 1);
	if (type == SLEEP)
		printf("%lu %d is sleeping\n", time, philo->id + 1);
	pthread_mutex_unlock(&philo->data->check_print);
}

int	checker_and_die(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->check_end);
	if (philo->data->end)
	{
		pthread_mutex_unlock(&philo->data->check_end);
		return (1);
	}
	if (get_time_ms() > philo->deadline_to_eat)
	{
		philo->data->end = 1;
		philo_print(philo, DIE);
		pthread_mutex_unlock(&philo->data->check_end);
		return (1);
	}
	pthread_mutex_unlock(&philo->data->check_end);
	return (0);
}

void	set_simulation_end(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->check_end);
	philo->data->end = 1;
	pthread_mutex_unlock(&philo->data->check_end);
}

void	check_logs(t_data *data)
{
	int	index;

	index = 0;
	pthread_mutex_lock(&data->check_end);
	while (index < data->number)
	{
		if (data->logs[index] < data->require_eat)
		{
			pthread_mutex_unlock(&data->check_end);
			return ;
		}
		index++;
	}
	data->end = 1;
	pthread_mutex_unlock(&data->check_end);
}

void	precise_sleep(t_philo *philo)
{
	long	end_timestamp;

	end_timestamp = get_time_ms() + philo->data->time_to_sleep;
	while (get_time_ms() < end_timestamp)
	{
		if (checker_and_die(philo))
			return ;
		usleep(100);
	}
}
