/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_args.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebigotte <ebigotte@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/12 11:15:53 by ebigotte          #+#    #+#             */
/*   Updated: 2025/03/14 11:45:54 by ebigotte         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft.h"

bool	check_args(int ac, char **av)
{
	int	i;
	int	tmp;

	if (ac != 5 && ac != 6)
	{
		usage();
		return (false);
	}
	i = 1;
	while (i < ac)
	{
		if (!ft_strdigit(av[i]))
		{
			printf("Error: argument %d is not a number\n", i);
			return (false);
		}
		tmp = ft_atoi(av[i]);
		if (tmp < 1)
		{
			printf("Error: argument %d is less than 1\n", i);
			return (false);
		}
		i++;
	}
	return (true);
}

void	init_fork(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->nb_philo)
	{
		pthread_mutex_init(&table->forks[i], NULL);
		i++;
	}
}

void	init_philo(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->nb_philo)
	{
		table->philo[i].id = i + 1;
		table->philo[i].ml = 0;
		table->philo[i].last_ml = table->start;
		pthread_mutex_init(&table->philo[i].meal, NULL);
		table->philo[i].left = &table->forks[i];
		table->philo[i].right = &table->forks[(i + 1) % table->nb_philo];
		table->philo[i].table = table;
		i++;
	}
}

void	get_args(t_table *table, int ac, char **av)
{
	table->nb_philo = ft_atoi(av[1]);
	table->t_die = ft_atoi(av[2]);
	table->t_eat = ft_atoi(av[3]);
	table->t_sleep = ft_atoi(av[4]);
	if (ac == 6)
		table->nb_meal = ft_atoi(av[5]);
	else
		table->nb_meal = -1;
	table->start = get_time_in_ms();
	table->running = 1;
	table->meal = 0;
	table->forks = ft_calloc(table->nb_philo + 1, sizeof(pthread_mutex_t));
	table->philo = ft_calloc(table->nb_philo + 1, sizeof(t_philo));
	init_fork(table);
	init_philo(table);
	pthread_mutex_init(&table->print, NULL);
	pthread_mutex_init(&table->lock, NULL);
}
