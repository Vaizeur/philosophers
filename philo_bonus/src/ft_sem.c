/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_sem.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odanyliu <odanyliu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 18:22:34 by odanyliu          #+#    #+#             */
/*   Updated: 2026/02/18 11:59:05 by odanyliu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	unset_all_semaphores(t_data *data, int unlink)
{
	int	i;

	sem_close(data->semaphores.sem_stop);
	sem_close(data->semaphores.sem_forks);
	sem_close(data->semaphores.sem_check_eat);
	sem_close(data->semaphores.sem_check_print);
	sem_close(data->semaphores.sem_check_forks);
	i = 0;
	while (i < data->config.number)
	{
		if (data->semaphores.sem_philo_check[i])
			sem_close(data->semaphores.sem_philo_check[i]);
		i++;
	}
	free(data->semaphores.sem_philo_check);
	if (unlink)
	{
		sem_unlink("/stop");
		sem_unlink("/forks");
		sem_unlink("/check_eat");
		sem_unlink("/check_print");
		sem_unlink("/check_forks");
	}
}

static int	open_global_semaphores(t_data *data)
{
	sem_unlink("/stop");
	sem_unlink("/forks");
	sem_unlink("/check_eat");
	sem_unlink("/check_print");
	sem_unlink("/check_forks");
	data->semaphores.sem_stop = sem_open("/stop", O_CREAT | O_EXCL, 0644, 1);
	if (data->semaphores.sem_stop == SEM_FAILED)
		return (1);
	data->semaphores.sem_check_forks = sem_open("/check_forks",
			O_CREAT | O_EXCL, 0644, data->config.number / 2);
	if (data->semaphores.sem_check_forks == SEM_FAILED)
		return (1);
	data->semaphores.sem_forks = sem_open("/forks", O_CREAT | O_EXCL, 0644,
			data->config.number);
	if (data->semaphores.sem_forks == SEM_FAILED)
		return (1);
	data->semaphores.sem_check_eat = sem_open("/check_eat", O_CREAT | O_EXCL,
			0644, 0);
	if (data->semaphores.sem_check_eat == SEM_FAILED)
		return (1);
	data->semaphores.sem_check_print = sem_open("/check_print",
			O_CREAT | O_EXCL, 0644, 1);
	if (data->semaphores.sem_check_print == SEM_FAILED)
		return (1);
	return (0);
}

static int	open_philo_semaphores(t_data *data)
{
	int		i;
	char	*name;

	data->semaphores.sem_philo_check = malloc(sizeof(sem_t *)
			* data->config.number);
	if (!data->semaphores.sem_philo_check)
		return (1);
	i = 0;
	while (i < data->config.number)
	{
		name = get_sem_name(i);
		if (!name)
			return (free(data->semaphores.sem_philo_check), 1);
		sem_unlink(name);
		data->semaphores.sem_philo_check[i] = sem_open(name, O_CREAT | O_EXCL,
				0644, 1);
		free(name);
		if (data->semaphores.sem_philo_check[i] == SEM_FAILED)
			return (free(data->semaphores.sem_philo_check), 1);
		i++;
	}
	return (0);
}

int	init_all_semaphores(t_data *data)
{
	if (open_global_semaphores(data) > 0)
		return (1);
	if (open_philo_semaphores(data) > 0)
		return (1);
	return (0);
}
