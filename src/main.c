/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebigotte <ebigotte@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/28 10:56:42 by ebigotte          #+#    #+#             */
/*   Updated: 2025/03/14 12:38:41 by ebigotte         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft.h"

void	usage(void)
{
	printf("Usage:\t./philo nb_philo time_to_die ");
	printf("time_to_eat time_to_sleep [number_of_meals]\n");
	printf("\tnb_philo:\t number of philosophers at the table\n");
	printf("\ttime_to_die:\t time in ms before a philosopher dies\n");
	printf("\ttime_to_eat:\t time in ms for a philosopher to eat\n");
	printf("\ttime_to_sleep:\t time in ms for a philosopher to sleep\n");
	printf("\tnumber_of_meals: number of meals before the simulation stops\n");
}

void	free_table(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->nb_philo)
	{
		pthread_mutex_destroy(&table->forks[i]);
		i++;
	}
	pthread_mutex_destroy(&table->print);
	free(table->forks);
	free(table->philo);
}

int	main(int ac, char **av)
{
	t_table	table;

	if (!check_args(ac, av))
		return (1);
	get_args(&table, ac, av);
	start_thread(&table);
	free_table(&table);
	return (0);
}
