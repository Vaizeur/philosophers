/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odanyliu <odanyliu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 08:48:37 by odanyliu          #+#    #+#             */
/*   Updated: 2026/02/12 19:01:33 by odanyliu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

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
	if (start_simulation(&data) > 0)
		printf("Erreur au lancement de la simulation\n");
	return (0);
}
