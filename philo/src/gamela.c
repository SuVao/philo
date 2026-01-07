/* ************************************************************************** */
/* */
/* :::      ::::::::   */
/* gamela.c                                           :+:      :+:    :+:   */
/* +:+ +:+         +:+     */
/* By: pesilva- <pesilva-@student.42lisboa.com    +#+  +:+       +#+        */
/* +#+#+#+#+#+   +#+           */
/* Created: 2025/01/25 19:07:54 by pesilva-          #+#    #+#             */
/* Updated: 2025/02/08 17:00:00 by pesilva-         ###   ########.fr       */
/* */
/* ************************************************************************** */

#include "../inc/philosophers.h"

/**
 * @brief Checks if a specific philosopher has exceeded the time to die.
 * Compares the current time with the last meal timestamp.
 * @param philo Pointer to the philosopher being checked.
 * @return true if the philosopher died, false if they are still alive or full.
 */
bool	found_dead_philo(t_philo *philo)
{
	long	t_die;
	long	time_passed;

	if (ft_get_bool(&philo->philo_mute, &philo->full))
		return (false);
	time_passed = get_current_time(philo->table) - \
			(ft_get_long(&philo->philo_mute, &philo->last_meal_time));
	t_die = philo->table->time_to_die;
	if (time_passed < t_die)
		return (false);
	return (true);
}

/**
 * @brief Checks if all philosophers have reached the required meal count.
 * If all are full, it updates their status flags to true.
 * @param philo Pointer to the array of philosophers.
 * @return true if everyone is satisfied, false otherwise.
 */
bool	all_full(t_philo *philo)
{
	int	i;
	int	required_meals;

	i = 0;
	required_meals = philo->table->nb_of_meals;
	if (required_meals == -1)
		return (false);
	while (i < philo->table->nr_philo)
	{
		if (ft_get_int(&philo[i].philo_mute, &philo[i].nb_philo_meals) < \
			required_meals)
			return (false);
		ft_set_bool(&philo[i].philo_mute, &philo[i].full, true);
		i++;
	}
	return (true);
}

/**
 * @brief Busy-wait loop that ensures the monitor doesn't start checking 
 * until all threads are properly initialized and seated.
 * @param table Pointer to the global table structure.
 */
void	waiting_for_philos(t_table *table)
{
	int	seated;

	while (1)
	{
		seated = ft_get_int(&table->table_mute, &table->philo_seated);
		if (all_philo_seats(&table->table_mute, seated, table->nr_philo))
			break ;
	}
}

/**
 * @brief The core validation check for the simulation.
 * Verifies both the "all full" condition and the "death" condition.
 * If either is met, it triggers the global stop simulation flag.
 * @param table Pointer to the global structure.
 * @param i Index of the philosopher to check.
 * @return true if simulation should continue, false if it must stop.
 */
bool	check_gamela(t_table *table, int i)
{
	if (all_full(table->philos))
	{
		ft_set_stop(&table->table_mute, &table->stop_simulation, true);
		return (false);
	}
	if (found_dead_philo(table->philos + i))
	{
		ft_set_stop(&table->table_mute, &table->stop_simulation, true);
		printf_mutex(DEAD, &table->philos[i]);
		return (false);
	}
	return (true);
}

/**
 * @brief The Monitor Routine (Grim Reaper).
 * Runs in a separate thread to constantly oversee the state of all philosophers.
 * It loops through the philosopher array and calls check_gamela for each.
 * @param table1 Void pointer to the global table structure.
 * @return NULL when simulation stops.
 */
void	*monitor_routine(void *table1)
{
	t_table	*table;
	int		i;

	table = (t_table *)table1;
	waiting_for_philos(table);
	while (!ft_get_bool(&table->table_mute, &table->stop_simulation))
	{
		i = 0;
		while (i < table->nr_philo)
		{
			if (!check_gamela(table, i))
				return (NULL);
			i++;
		}
		usleep(500); // Small delay to prevent CPU over-usage
	}
	return (NULL);
}