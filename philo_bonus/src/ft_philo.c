/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_philo.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odanyliu <odanyliu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 15:27:41 by odanyliu          #+#    #+#             */
/*   Updated: 2026/02/18 11:20:14 by odanyliu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

int	philo_sleep(t_philo *philo)
{
	if (need_stop(philo))
		return (1);
	philo_print(philo, SLEEP);
	usleep(philo->data->config.time_to_sleep * 1000);
	return (0);
}

int	philo_thinks(t_philo *philo)
{
	if (need_stop(philo))
		return (1);
	philo_print(philo, THINKS);
	usleep(500);
	return (0);
}

int	philo_eat_spaghetti(t_philo *philo)
{
	sem_t	*forks;

	if (need_stop(philo))
		return (1);
	philo_print(philo, EAT);
	forks = philo->data->semaphores.sem_forks;
	philo->eat_count++;
	if (philo->eat_count == philo->data->config.require_eat)
		sem_post(philo->data->semaphores.sem_check_eat);
	sem_wait(philo->data->semaphores.sem_philo_check[philo->id]);
	philo->deadline_to_eat = get_time_ms() + philo->data->config.time_to_die;
	sem_post(philo->data->semaphores.sem_philo_check[philo->id]);
	usleep(philo->data->config.time_to_eat * 1000);
	sem_post(forks);
	sem_post(forks);
	sem_post(philo->data->semaphores.sem_check_forks);
	return (0);
}

int	philo_take_forks(t_philo *philo)
{
	sem_t	*forks;

	forks = philo->data->semaphores.sem_forks;
	sem_wait(philo->data->semaphores.sem_check_forks);
	if (need_stop(philo))
		return (1);
	sem_wait(forks);
	if (need_stop(philo))
		return (1);
	philo_print(philo, FORK);
	sem_wait(forks);
	if (need_stop(philo))
		return (1);
	philo_print(philo, FORK);
	return (0);
}
