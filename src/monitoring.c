/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitoring.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebigotte <ebigotte@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/12 15:15:53 by ebigotte          #+#    #+#             */
/*   Updated: 2025/03/14 12:25:19 by ebigotte         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft.h"

bool	all_philo_meal(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->nb_philo)
	{
		pthread_mutex_lock(&table->philo[i].meal);
		if (table->philo[i].ml < table->nb_meal)
		{
			pthread_mutex_unlock(&table->philo[i].meal);
			return (false);
		}
		pthread_mutex_unlock(&table->philo[i].meal);
		i++;
	}
	return (true);
}

void	check_meal(t_table *table)
{
	pthread_mutex_lock(&table->lock);
	if (table->nb_meal != -1 && all_philo_meal(table))
		table->running = false;
	pthread_mutex_unlock(&table->lock);
}

void	check_death(t_table *table)
{
	int			i;
	long long	tmp;
	long long	time;

	i = 0;
	while (i < table->nb_philo)
	{
		pthread_mutex_lock(&table->philo[i].meal);
		tmp = get_time_in_ms();
		time = tmp - table->philo[i].last_ml;
		pthread_mutex_unlock(&table->philo[i].meal);
		if (time > table->t_die)
		{
			print_action(&table->philo[i], "died");
			pthread_mutex_lock(&table->lock);
			table->running = false;
			pthread_mutex_unlock(&table->lock);
			return ;
		}
		i++;
	}
}

bool	is_running(t_table *table)
{
	check_meal(table);
	pthread_mutex_lock(&table->lock);
	if (table->running)
	{
		pthread_mutex_unlock(&table->lock);
		return (true);
	}
	pthread_mutex_unlock(&table->lock);
	return (false);
}

void	*monitoring(void *arg)
{
	t_table	*table;

	table = (t_table *)arg;
	while (1)
	{
		if (!is_running(table))
			break ;
		check_death(table);
		usleep(1000);
	}
	return (NULL);
}
