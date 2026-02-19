/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_init.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odanyliu <odanyliu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 14:43:14 by odanyliu          #+#    #+#             */
/*   Updated: 2026/02/18 14:48:02 by odanyliu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	init_philo(t_philo *philo, pthread_mutex_t *forks, int index,
		t_data *data)
{
	*philo = (t_philo){0};
	philo->data = data;
	philo->id = index;
	philo->self = &forks[index];
	if (philo->id % 2 == 0)
	{
		if (philo->id == 0)
			philo->neighbor = &forks[philo->data->number - 1];
		else
			philo->neighbor = &forks[philo->id - 1];
		return ;
	}
	if (philo->id == philo->data->number - 1)
		philo->neighbor = &forks[0];
	else
		philo->neighbor = &forks[philo->id + 1];
}

int	init_data(t_data *data, t_philo **philo, int **logs,
		pthread_mutex_t **forks)
{
	*philo = (t_philo *)ft_calloc(data->number, sizeof(t_philo));
	if (!*philo)
		return (1);
	*logs = (int *)ft_calloc(data->number, sizeof(int));
	if (!*logs)
		return (free(*philo), 1);
	*forks = (pthread_mutex_t *)ft_calloc(data->number,
			sizeof(pthread_mutex_t));
	if (!*forks)
		return (free(*philo), free(*logs), 1);
	return (0);
}

int	init_mutexes_and_logs(t_data *data, int *logs,
		pthread_mutex_t *forks)
{
	int	i;

	i = 0;
	while (i < data->number)
	{
		if (pthread_mutex_init(&forks[i], NULL) != 0)
			return (1);
		logs[i] = 0;
		i++;
	}
	return (0);
}
