/* ************************************************************************** */
/* */
/* :::      ::::::::   */
/* init_table.c                                       :+:      :+:    :+:   */
/* +:+ +:+         +:+     */
/* By: pesilva- <pesilva-@student.42lisboa.com    +#+  +:+       +#+        */
/* +#+#+#+#+#+   +#+           */
/* Created: 2025/01/26 10:19:37 by pesilva-          #+#    #+#             */
/* Updated: 2025/02/08 17:50:00 by pesilva-         ###   ########.fr       */
/* */
/* ************************************************************************** */

#include "../inc/philosophers.h"

/**
 * @brief Initializes an individual philosopher structure.
 * Sets the ID, meal counters, and assigns the left/right fork pointers.
 * * Note: To prevent deadlocks, the first philosopher (index 0) has their
 * fork picking order swapped compared to the others.
 * * @param philos Pointer to the array of philosophers.
 * @param i Index of the philosopher being created.
 * @param table Pointer to the global table structure.
 * @return The initialized philosopher structure.
 */
t_philo	create_philo(t_philo *philos, long i, t_table *table)
{
	philos[i].philo_id = i + 1;
	philos[i].last_meal_time = 0;
	philos[i].full = false;
	philos[i].thread_id = i;
	philos[i].sync_phi = false;
	philos[i].table = table;
	philos[i].is_eat = false;
	philos[i].nb_philo_meals = 0;
	if (i != 0)
	{
		philos[i].left_fork = &table->forks[i];
		philos[i].right_fork = &table->forks[(i + 1) % table->nr_philo];
	}
	else
	{
		philos[i].left_fork = &table->forks[(i + 1) % table->nr_philo];
		philos[i].right_fork = &table->forks[i];
	}
	ft_mutex_handler(&philos[i].philo_mute, INIT);
	return (philos[i]);
}

/**
 * @brief Initializes an individual fork structure and its mutex.
 * @param forks_table Pointer to the array of forks.
 * @param i Index of the fork being created.
 * @return The initialized fork structure.
 */
t_fork	create_forks(t_fork *forks_table, long i)
{
	forks_table[i].fork_id = i;
	ft_mutex_handler(&forks_table[i].fork, INIT);
	return (forks_table[i]);
}

/**
 * @brief Allocates and initializes the array of forks on the table.
 * @param table Pointer to the global table structure.
 * @param forks_table Pointer to the fork array pointer to be allocated.
 */
void	puting_the_forks_on_the_table(t_table *table, t_fork **forks_table)
{
	long	i;

	*forks_table = malloc(sizeof(t_fork) * table->nr_philo);
	if (!(*forks_table))
	{
		printf("Error: failed to allocate memory for forks_table\n");
		return ;
	}
	i = 0;
	while (i < table->nr_philo)
	{
		(*forks_table)[i] = create_forks(*forks_table, i);
		i++;
	}
	table->forks = *forks_table;
}

/**
 * @brief Allocates and initializes the array of philosophers.
 * Each philosopher is assigned their place and resources at the table.
 * @param table Pointer to the global table structure.
 * @param philos Pointer to the philosopher array pointer to be allocated.
 */
void	seating_the_gentlemans(t_table *table, t_philo **philos)
{
	long	i;

	*philos = malloc(sizeof(t_philo) * table->nr_philo);
	if (!(*philos))
	{
		printf("Error: failed to allocate memory for philos\n");
		washing_dishes(table);
		return ;
	}
	table->philos = *philos;
	i = 0;
	while (i < table->nr_philo)
	{
		(*philos)[i] = create_philo(*philos, i, table);
		i++;
	}
}