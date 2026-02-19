/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parsing.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odanyliu <odanyliu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 11:48:28 by odanyliu          #+#    #+#             */
/*   Updated: 2026/02/18 15:01:09 by odanyliu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

static int	is_valid_number(char *s)
{
	int	check;

	check = 0;
	if (*s && (*s == '+' || *s == '-'))
		s++;
	while (*s)
	{
		if (!ft_isdigit(*s))
			return (0);
		s++;
		check = 1;
	}
	return (check);
}

static int	ft_atoi_safe(const char *nptr, int *overflow)
{
	int		sign;
	long	result;

	sign = 1;
	result = 0;
	while (*nptr && ft_isspace(*nptr))
		nptr++;
	if (*nptr == '+' || *nptr == '-')
	{
		if (*nptr == '-')
			sign = -sign;
		nptr++;
	}
	while (*nptr >= '0' && *nptr <= '9')
	{
		result = (result * 10) + (*nptr - '0');
		if (result > INT_MAX)
		{
			*overflow = 1;
			return (INT_MAX);
		}
		nptr++;
	}
	*overflow = 0;
	return (result * sign);
}

static int	set_data(int *res, char *arg)
{
	int	secure;

	if (!is_valid_number(arg))
		return (1);
	*res = ft_atoi_safe(arg, &secure);
	if (secure)
		return (1);
	if (*res <= 0)
		return (1);
	return (0);
}

void	print_error(int arg)
{
	printf("Input error : invalid <%d> argument\n", arg);
}

int	parse(int argc, char **argv, t_data *data)
{
	*data = (t_data){0};
	data->end = 0;
	data->require_eat = -1;
	pthread_mutex_init(&data->check_end, NULL);
	pthread_mutex_init(&data->check_eat, NULL);
	pthread_mutex_init(&data->check_print, NULL);
	if (set_data(&data->number, argv[1]) > 0)
		return (print_error(1), 1);
	if (set_data(&data->time_to_die, argv[2]) > 0)
		return (print_error(2), 1);
	if (set_data(&data->time_to_eat, argv[3]) > 0)
		return (print_error(3), 1);
	if (set_data(&data->time_to_sleep, argv[4]) > 0)
		return (print_error(4), 1);
	if (argc == 6)
	{
		if (set_data(&data->require_eat, argv[5]) > 0)
			return (print_error(5), 1);
	}
	return (0);
}
