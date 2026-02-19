/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odanyliu <odanyliu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 14:21:20 by odanyliu          #+#    #+#             */
/*   Updated: 2026/02/12 17:51:49 by odanyliu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

static size_t	get_itoa_size(long n)
{
	size_t	result;

	result = 0;
	if (n == 0)
		return (1);
	while (n != 0)
	{
		n /= 10;
		result++;
	}
	return (result);
}

static char	*ft_reverse_str(char *str, int size)
{
	char	temp;
	int		i;
	int		j;

	i = 0;
	if (*str == '-')
		i = 1;
	j = size - 1;
	while (i < j)
	{
		temp = str[i];
		str[i] = str[j];
		str[j] = temp;
		i++;
		j--;
	}
	str[size] = '\0';
	return (str);
}

static char	*ft_itoa_2(char *result, long nb, int size)
{
	int	index;

	index = 0;
	if (*result == '-')
		index = 1;
	if (nb == 0)
		result[index++] = '0';
	while (nb > 0)
	{
		result[index++] = (nb % 10) + '0';
		nb /= 10;
	}
	return (ft_reverse_str(result, size));
}

char	*ft_itoa(int n)
{
	long	nb;
	int		sign;
	size_t	size;
	char	*result;

	sign = 0;
	nb = n;
	if (nb < 0)
	{
		nb = -nb;
		sign = 1;
	}
	size = get_itoa_size(nb);
	result = malloc(size + sign + 1);
	if (!result)
		return (NULL);
	memset(result, 0, size + sign + 1);
	if (sign)
		result[0] = '-';
	return (ft_itoa_2(result, nb, size + sign));
}
