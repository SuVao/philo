/* ************************************************************************** */
/* */
/* :::      ::::::::   */
/* cleaning_house.c                                   :+:      :+:    :+:   */
/* +:+ +:+         +:+     */
/* By: pesilva- <pesilva-@student.42lisboa.com    +#+  +:+       +#+        */
/* +#+#+#+#+#+   +#+           */
/* Created: 2025/01/25 19:06:38 by pesilva-          #+#    #+#             */
/* Updated: 2025/02/08 16:27:29 by pesilva-         ###   ########.fr       */
/* */
/* ************************************************************************** */

#include "../inc/philosophers.h"

/**
 * @brief Destroys all fork mutexes and frees the forks array.
 * This is the primary cleanup function for the table's resources.
 * Calls kickoff_the_clients at the end to clean up philosopher data.
 * @param table Pointer to the global table structure.
 */
void	washing_dishes(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->nr_philo)
	{
		ft_mutex_handler(&table->forks[i].fork, DESTROY);
		i++;
	}
	if (table->forks)
	{
		free(table->forks);
		table->forks = NULL;
	}
	kickoff_the_clients(table);
}

/**
 * @brief Frees the memory allocated for the philosophers array.
 * @param table Pointer to the global table structure.
 */
void	kickoff_the_clients(t_table *table)
{
	if (table->philos)
	{
		free(table->philos);
		table->philos = NULL;
	}
}

/**
 * @brief Handles the thinking routine and synchronization.
 * It calculates a small delay for thinkers to prevent them from 
 * instantly re-grabbing forks, which helps in avoiding starvation 
 * and improving simulation fairness, especially in odd-numbered setups.
 * @param philo Pointer to the philosopher structure.
 */
void	ft_philo_thinks(t_philo *philo)
{
	long	t_eat;
	long	t_sleep;

	printf_mutex(THINKING, philo);
	t_eat = philo->table->time_to_eat;
	t_sleep = philo->table->time_to_sleep;
	if (philo->table->nr_philo % 2 == 0)
	{
		if (t_eat > t_sleep)
			usleep((t_eat - t_sleep) * 1000);
	}
	else
	{
		if (t_eat * 2 > t_sleep)
			usleep((t_eat * 2 - t_sleep) * 1000);
	}
}