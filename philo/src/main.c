/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odanyliu <odanyliu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 08:48:37 by odanyliu          #+#    #+#             */
/*   Updated: 2026/02/18 14:43:42 by odanyliu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

static int	create_threads(t_data *data, t_philo *philo, pthread_mutex_t *forks)
{
	int	i;

	i = 0;
	data->started = get_time_ms();
	while (i < data->number)
	{
		init_philo(&philo[i], forks, i, data);
		if (pthread_create(&philo[i].thread, NULL, start_simulation,
				&philo[i]) != 0)
		{
			pthread_mutex_lock(&data->check_end);
			data->end = 1;
			pthread_mutex_unlock(&data->check_end);
			data->number = i;
			return (1);
		}
		i++;
	}
	return (0);
}

int	start(t_data *data)
{
	t_philo			*philo;
	int				*logs;
	pthread_mutex_t	*forks;
	int				i;

	if (init_data(data, &philo, &logs, &forks) != 0)
		return (1);
	data->logs = logs;
	if (init_mutexes_and_logs(data, logs, forks))
		return (free(philo), free(logs), free(forks), 1);
	create_threads(data, philo, forks);
	i = 0;
	while (i < data->number)
	{
		pthread_join(philo[i].thread, NULL);
		i++;
	}
	free(philo);
	free(logs);
	free(forks);
	return (0);
}

int	main(int argc, char **argv)
{
	t_data	data;

	data = (t_data){0};
	if ((argc != 5) && (argc != 6))
	{
		printf("Invalid input\n");
		return (0);
	}
	if (parse(argc, argv, &data) > 0)
		return (0);
	start(&data);
	return (0);
}
