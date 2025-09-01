/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft.h                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebigotte <ebigotte@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 14:46:06 by ebigotte          #+#    #+#             */
/*   Updated: 2025/03/14 12:35:38 by ebigotte         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_H
# define FT_H

# include <stdbool.h>
# include <stdint.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/time.h>

typedef struct s_table	t_table;

typedef struct s_philo
{
	int					id;
	int					ml;
	long long			last_ml;
	pthread_t			thread;
	pthread_mutex_t		meal;
	pthread_mutex_t		*left;
	pthread_mutex_t		*right;
	t_table				*table;
}						t_philo;

typedef struct s_table
{
	int					nb_philo;
	int					t_die;
	int					t_eat;
	int					t_sleep;
	int					nb_meal;
	int					running;
	int					meal;
	long long			start;
	pthread_t			monitor;
	pthread_mutex_t		*forks;
	pthread_mutex_t		print;
	pthread_mutex_t		lock;
	t_philo				*philo;
}						t_table;

//		Parsing
bool		check_args(int ac, char **av);
void		get_args(t_table *table, int ac, char **av);

//		Routine
bool		is_running(t_table *table);
void		print_action(t_philo *philo, char *str);
void		start_thread(t_table *table);
void		*monitoring(void *arg);

//		Utils
long long	get_time_in_ms(void);
void		usage(void);
void		*ft_calloc(size_t count, size_t size);
int			ft_atoi(const char *str);
bool		ft_strdigit(char *str);

#endif
