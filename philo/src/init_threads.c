/* ************************************************************************** */
/* */
/* :::      ::::::::   */
/* init_threads.c                                     :+:      :+:    :+:   */
/* +:+ +:+         +:+     */
/* By: pesilva- <pesilva-@student.42lisboa.com    +#+  +:+       +#+        */
/* +#+#+#+#+#+   +#+           */
/* Created: 2025/01/25 19:17:15 by pesilva-          #+#    #+#             */
/* Updated: 2025/02/08 18:15:00 by pesilva-         ###   ########.fr       */
/* */
/* ************************************************************************** */

#include "../inc/philosophers.h"

/**
 * @brief Launches all philosopher threads and the monitor thread.
 * Once all threads are created, it records the start time and sets the 
 * synchronization flag to 'true' to start the simulation simultaneously.
 * @param table Pointer to the global table structure.
 */
void	ft_create_thread(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->nr_philo)
	{
		if (pthread_create(&table->philos[i].thread_id, NULL, \
						&dog_life, &table->philos[i]) != 0)
		{
			printf("Error: failed to create thread\n");
			return ;
		}
		i++;
	}
	if (pthread_create(&table->monitor, NULL, &monitor_routine, table) != 0)
	{
		printf("Error: failed to create the monitor\n");
		return ;
	}
	table->start_time = get_current_time(table);
	ft_set_bool(&table->table_mute, &table->sync, true);
}

/**
 * @brief Thread-safe check to see if all philosophers have reached the table.
 * Used by the monitor to wait until everyone is ready.
 * @param mutex Pointer to the table's mutex.
 * @param philos Current count of seated philosophers.
 * @param philo_nr Total number of philosophers expected.
 * @return true if all philosophers are seated, false otherwise.
 */
bool	all_philo_seats(pthread_mutex_t *mutex, int philos, int philo_nr)
{
	bool	is_everyone_ready;

	is_everyone_ready = false;
	ft_mutex_handler(mutex, LOCK);
	if (philos == philo_nr)
		is_everyone_ready = true;
	ft_mutex_handler(mutex, UNLOCK);
	return (is_everyone_ready);
}

/**
 * @brief Thread-safe setter for the global stop simulation flag.
 * @param mutex Pointer to the table's mutex.
 * @param stop Pointer to the stop_simulation boolean.
 * @param val The value to set (usually true).
 */
void	ft_set_stop(pthread_mutex_t *mutex, bool *stop, bool val)
{
	ft_mutex_handler(mutex, LOCK);
	*stop = val;
	ft_mutex_handler(mutex, UNLOCK);
}

/**
 * @brief Waits for all philosopher threads to complete their execution.
 * Also detaches the monitor thread to ensure resources are cleaned up.
 * @param table Pointer to the global table structure.
 */
void	ft_thread_join(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->nr_philo)
	{
		if (pthread_join(table->philos[i].thread_id, NULL) != 0)
		{
			printf("Error: failed to join thread\n");
			return ;
		}
		i++;
	}
	if (pthread_detach(table->monitor) != 0)
	{
		printf("Error: failed to detach monitor thread\n");
		return ;
	}
}