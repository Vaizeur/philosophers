/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_init.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odanyliu <odanyliu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 17:53:42 by odanyliu          #+#    #+#             */
/*   Updated: 2026/02/17 15:49:13 by odanyliu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	set_default_data_philo(t_philo *philo, int index, t_data *data)
{
	*philo = (t_philo){0};
	philo->data = data;
	philo->id = index;
}

int	init_data(t_data *data, t_philo **philo_list)
{
	if (init_all_semaphores(data) > 0)
		return (1);
	*philo_list = ft_calloc(data->config.number, sizeof(t_philo));
	if (!*philo_list)
		return (unset_all_semaphores(data, 1), 1);
	data->pids_list = malloc(sizeof(pid_t) * data->config.number);
	if (!data->pids_list)
		return (unset_all_semaphores(data, 1), free(*philo_list), 1);
	data->ptr = *philo_list;
	return (0);
}
