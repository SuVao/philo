/* ************************************************************************** */
/* */
/* :::      ::::::::   */
/* dinner.c                                           :+:      :+:    :+:   */
/* +:+ +:+         +:+     */
/* By: pesilva- <pesilva-@student.42lisboa.com    +#+  +:+       +#+        */
/* +#+#+#+#+#+   +#+           */
/* Created: 2025/01/25 19:07:06 by pesilva-          #+#    #+#             */
/* Updated: 2025/02/08 16:26:54 by pesilva-         ###   ########.fr       */
/* */
/* ************************************************************************** */

#include "../inc/philosophers.h"
#include <unistd.h>

/**
 * @brief Orchestrates the simulation lifecycle.
 * Starts all threads, waits for them to finish (join), and sets the 
 * final simulation stop flag.
 * @param table Pointer to the global table structure.
 * @param philo Pointer to the philo structure (unused in this specific wrapper).
 */
void	mutex_threads(t_table *table, t_philo *philo)
{
	(void)philo;
	ft_create_thread(table);
	ft_thread_join(table);
	ft_set_bool(&table->table_mute, &table->stop_simulation, true);
}

/**
 * @brief Unified wrapper for pthread_mutex operations.
 * Simplifies syntax and improves readability for common mutex tasks.
 * @param mutex Pointer to the mutex to be handled.
 * @param code Operation code (LOCK, UNLOCK, INIT, DESTROY).
 */
void	ft_mutex_handler(pthread_mutex_t *mutex, t_code code)
{
	if (code == LOCK)
		pthread_mutex_lock(mutex);
	else if (code == UNLOCK)
		pthread_mutex_unlock(mutex);
	else if (code == INIT)
		pthread_mutex_init(mutex, NULL);
	else if (code == DESTROY)
		pthread_mutex_destroy(mutex);
}

/**
 * @brief Prevents philosophers from starting before the monitor is ready.
 * Creates a "gate" that stays closed until the sync flag is set to true.
 * @param philos Pointer to the philosopher structure.
 */
void	ft_sync_threads(t_philo *philos)
{
	while (!ft_get_bool(&philos->table->table_mute, &philos->table->sync))
		;
}

/**
 * @brief Safely increments the count of philosophers ready at the table.
 * @param mutex Pointer to the table's main mutex.
 * @param philo_seated Pointer to the global counter.
 */
void	ft_one_more_seated(pthread_mutex_t *mutex, int *philo_seated)
{
	ft_mutex_handler(mutex, LOCK);
	(*philo_seated)++;
	ft_mutex_handler(mutex, UNLOCK);
}

/**
 * @brief The main routine for each philosopher thread.
 * 1. Synchronizes start and sets the first meal timestamp.
 * 2. Implements staggered starts (odd/even) to prevent instant deadlocks.
 * 3. Enters the simulation loop: Eat -> Sleep -> Think.
 * @param philo1 Void pointer to the t_philo structure.
 * @return NULL when simulation ends or philosopher is full.
 */
void	*dog_life(void *philo1)
{
	t_philo	*philo;
	t_table	*table;

	philo = (t_philo *)philo1;
	table = philo->table;
	ft_sync_threads(philo);
	ft_one_more_seated(&table->table_mute, &table->philo_seated);
	ft_set_long(&philo->philo_mute, &philo->last_meal_time, \
		get_current_time(table));
	if (table->nr_philo % 2 == 0 && philo->philo_id % 2 == 1)
		ft_usleep(table->time_to_eat, table);
	else if (table->nr_philo % 2 == 1 && philo->philo_id % 2 == 0)
		ft_usleep(table->time_to_eat, table);
	while (!ft_get_stop(&table->table_mute, &table->stop_simulation))
	{
		ft_eat_routine(philo);
		if (table->nr_philo == 1)
		{
			ft_usleep(table->time_to_die, table);
			return (NULL);
		}
		if (ft_get_bool(&philo->philo_mute, &philo->full))
			return (NULL);
		printf_mutex(SLEEP, philo);
		ft_usleep(table->time_to_sleep, table);
		ft_philo_thinks(philo);
	}
	return (NULL);
}