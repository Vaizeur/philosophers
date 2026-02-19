/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_philo.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odanyliu <odanyliu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 11:46:54 by odanyliu          #+#    #+#             */
/*   Updated: 2026/02/18 15:38:47 by odanyliu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

int	philo_take_forks(t_philo *philo)
{
	pthread_mutex_t	*first;
	pthread_mutex_t	*second;

	first = philo->self;
	second = philo->neighbor;
	if (philo->self > philo->neighbor)
	{
		first = philo->neighbor;
		second = philo->self;
	}
	pthread_mutex_lock(first);
	if (checker_and_die(philo))
	{
		pthread_mutex_unlock(first);
		return (1);
	}
	philo_print(philo, FORK);
	pthread_mutex_lock(second);
	if (checker_and_die(philo))
	{
		pthread_mutex_unlock(first);
		pthread_mutex_unlock(second);
		return (1);
	}
	return (philo_print(philo, FORK), 0);
}

void	handle_eat(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->check_eat);
	philo->deadline_to_eat = get_time_ms() + philo->data->time_to_die;
	pthread_mutex_unlock(&philo->data->check_eat);
	if (philo->data->require_eat != -1)
	{
		pthread_mutex_lock(&philo->data->check_eat);
		philo->data->logs[philo->id]++;
		check_logs(philo->data);
		pthread_mutex_unlock(&philo->data->check_eat);
	}
	usleep(philo->data->time_to_eat * 1000);
}

void	philo_eat_spaghetti(t_philo *philo)
{
	philo_print(philo, EAT);
	handle_eat(philo);
	if (philo->self < philo->neighbor)
	{
		pthread_mutex_unlock(philo->self);
		pthread_mutex_unlock(philo->neighbor);
	}
	else
	{
		pthread_mutex_unlock(philo->neighbor);
		pthread_mutex_unlock(philo->self);
	}
}

void	philo_sleep(t_philo *philo)
{
	if (checker_and_die(philo))
		return ;
	philo_print(philo, SLEEP);
	precise_sleep(philo);
	if (!checker_and_die(philo) && philo->data->number % 2 == 1)
	{
		philo_print(philo, THINKS);
		usleep((philo->data->time_to_eat / 2) * 1000);
		return ;
	}
}

void	*start_simulation(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	philo->deadline_to_eat = get_time_ms() + philo->data->time_to_die;
	if (philo->data->number == 1)
	{
		philo_print(philo, FORK);
		usleep(philo->data->time_to_die * 1000);
		philo_print(philo, DIE);
		return (NULL);
	}
	pthread_mutex_lock(&philo->data->check_end);
	while (!philo->data->end)
	{
		pthread_mutex_unlock(&philo->data->check_end);
		if (philo_take_forks(philo))
			return (NULL);
		philo_eat_spaghetti(philo);
		philo_sleep(philo);
		pthread_mutex_lock(&philo->data->check_end);
	}
	pthread_mutex_unlock(&philo->data->check_end);
	return (NULL);
}
