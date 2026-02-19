/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odanyliu <odanyliu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 13:43:36 by odanyliu          #+#    #+#             */
/*   Updated: 2026/02/18 16:45:03 by odanyliu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	philo_print(t_philo *philo, t_message type)
{
	int	time;

	time = get_time_ms() - philo->data->started_timestamp;
	if (type == DIE)
	{
		sem_wait(philo->data->semaphores.sem_check_print);
		printf("%d %d is die\n", time, philo->id + 1);
		return ;
	}
	if (need_stop(philo))
		return ;
	sem_wait(philo->data->semaphores.sem_check_print);
	if (need_stop(philo))
		return ;
	if (type == EAT)
		printf("%d %d is eating\n", time, philo->id + 1);
	if (type == FORK)
		printf("%d %d has taken a fork\n", time, philo->id + 1);
	if (type == THINKS)
		printf("%d %d is thinking\n", time, philo->id + 1);
	if (type == SLEEP)
		printf("%d %d is sleeping\n", time, philo->id + 1);
	sem_post(philo->data->semaphores.sem_check_print);
}

char	*get_sem_name(int id)
{
	char	*res;
	char	*id_str;
	size_t	len_prefix;
	size_t	len_id;

	id_str = ft_itoa(id);
	if (!id_str)
		return (NULL);
	len_prefix = ft_strlen("/philo_sem_");
	len_id = ft_strlen(id_str);
	res = ft_calloc(len_prefix + len_id + 1, 1);
	if (!res)
		return (free(id_str), NULL);
	ft_strcpy(res, "/philo_sem_");
	ft_strcpy(res + len_prefix, id_str);
	free(id_str);
	return (res);
}

void	wait_all(t_data *data, t_philo *philo_list, int has_monitor,
		pthread_t monitor)
{
	int	i;

	i = 0;
	waitpid(-1, NULL, 0);
	sem_wait(data->semaphores.sem_stop);
	data->end_simulation = 1;
	sem_post(data->semaphores.sem_stop);
	while (i < data->config.number)
	{
		sem_post(data->semaphores.sem_check_eat);
		kill(data->pids_list[i], SIGKILL);
		i++;
	}
	if (has_monitor)
		pthread_join(monitor, NULL);
	unset_all_semaphores(data, 1);
	free(philo_list);
	free(data->pids_list);
}

int	fork_error(t_data *data, t_philo *philo, int created)
{
	int	i;

	write(2, "fork error :(\n", 15);
	i = 0;
	while (i < created)
	{
		kill(data->pids_list[i], SIGKILL);
		i++;
	}
	wait_all(data, philo, 0, 0);
	return (1);
}
