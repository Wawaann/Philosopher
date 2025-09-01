/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebigotte <ebigotte@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/12 11:58:41 by ebigotte          #+#    #+#             */
/*   Updated: 2025/03/14 12:42:11 by ebigotte         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft.h"

void	print_action(t_philo *philo, char *str)
{
	long long	time;

	time = get_time_in_ms() - philo->table->start;
	if (!is_running(philo->table))
		return ;
	pthread_mutex_lock(&philo->table->print);
	printf("%lld %d %s\n", time, philo->id, str);
	pthread_mutex_unlock(&philo->table->print);
}

void	take_fork(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(philo->left);
		print_action(philo, "has taken a fork");
		pthread_mutex_lock(philo->right);
		print_action(philo, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(philo->right);
		print_action(philo, "has taken a fork");
		pthread_mutex_lock(philo->left);
		print_action(philo, "has taken a fork");
	}
}

void	release_fork(t_philo *philo)
{
	pthread_mutex_unlock(philo->left);
	pthread_mutex_unlock(philo->right);
}

void	*routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	while (1)
	{
		if (!is_running(philo->table))
			break ;
		take_fork(philo);
		print_action(philo, "is eating");
		usleep(philo->table->t_eat * 1000);
		pthread_mutex_lock(&philo->meal);
		philo->ml++;
		philo->last_ml = get_time_in_ms();
		pthread_mutex_unlock(&philo->meal);
		release_fork(philo);
		print_action(philo, "is sleeping");
		usleep(philo->table->t_sleep * 1000);
		print_action(philo, "is thinking");
		usleep(1000);
	}
	return (NULL);
}

void	start_thread(t_table *table)
{
	int	i;

	i = 0;
	if (table->nb_philo == 1)
	{
		printf("0 1 is thinking\n");
		printf("1 1 has taken a fork\n");
		usleep(table->t_die * 1000);
		printf("%lld 1 died\n", table->t_die + (long long)1);
		return ;
	}
	while (i < table->nb_philo)
	{
		pthread_create(&table->philo[i].thread, NULL, routine,
			&table->philo[i]);
		i++;
	}
	pthread_create(&table->monitor, NULL, monitoring, table);
	i = 0;
	while (i < table->nb_philo)
	{
		pthread_join(table->philo[i].thread, NULL);
		i++;
	}
	pthread_join(table->monitor, NULL);
}
