/* ************************************************************************** */
/* */
/* :::      ::::::::   */
/* routines.c                                         :+:      :+:    :+:   */
/* +:+ +:+         +:+     */
/* By: pesilva- <pesilva-@student.42lisboa.com    +#+  +:+       +#+        */
/* +#+#+#+#+#+   +#+           */
/* Created: 2025/01/25 19:06:23 by pesilva-          #+#    #+#             */
/* Updated: 2025/02/08 01:05:42 by pesilva-         ###   ########.fr       */
/* */
/* ************************************************************************** */

#include "../inc/philosophers.h"

/**
 * @brief Thread-safe getter for the global simulation stop flag.
 * @param mutex Pointer to the table's main mutex.
 * @param stop Pointer to the stop_simulation boolean.
 * @return The current value of the stop flag.
 */
bool	ft_get_stop(pthread_mutex_t *mutex, bool *stop)
{
	bool	val;

	ft_mutex_handler(mutex, LOCK);
	val = *stop;
	ft_mutex_handler(mutex, UNLOCK);
	return (val);
}

/**
 * @brief Updates a philosopher's internal state after starting to eat.
 * Sets the last meal timestamp and increments the meal counter.
 * @param philo Pointer to the philosopher structure.
 * @param time The timestamp when the meal started.
 */
void	set_eat_data(t_philo *philo, long time)
{
	int	current_meals;

	ft_set_long(&philo->philo_mute, &philo->last_meal_time, time);
	current_meals = ft_get_int(&philo->philo_mute, &philo->nb_philo_meals);
	ft_set_int(&philo->philo_mute, &philo->nb_philo_meals, current_meals + 1);
}

/**
 * @brief The core eating logic for a philosopher.
 * 1. Locks the left fork (and handles the single philosopher edge case).
 * 2. Locks the right fork.
 * 3. Logs the eating status and updates meal data.
 * 4. Sleeps for the duration of time_to_eat.
 * 5. Releases both forks and checks if the meal goal is reached.
 * @param philo Pointer to the philosopher structure.
 */
void	ft_eat_routine(t_philo *philo)
{
	long	time;

	ft_mutex_handler(&philo->left_fork->fork, LOCK);
	printf_mutex(LEFT_FORK, philo);
	if (philo->table->nr_philo == 1)
	{
		ft_mutex_handler(&philo->left_fork->fork, UNLOCK);
		return ;
	}
	ft_mutex_handler(&philo->right_fork->fork, LOCK);
	printf_mutex(RIGHT_FORK, philo);
	ft_set_bool(&philo->philo_mute, &philo->is_eat, true);
	printf_mutex(EAT, philo);
	time = get_current_time(philo->table);
	set_eat_data(philo, time);
	ft_usleep(philo->table->time_to_eat, philo->table);
	ft_mutex_handler(&philo->left_fork->fork, UNLOCK);
	ft_mutex_handler(&philo->right_fork->fork, UNLOCK);
	ft_set_bool(&philo->philo_mute, &philo->is_eat, false);
	if (philo->table->nb_of_meals > 0 && ft_get_int(&philo->philo_mute, \
		&philo->nb_philo_meals) == philo->table->nb_of_meals)
	{
		ft_philo_thinks(philo);
		ft_set_bool(&philo->philo_mute, &philo->full, true);
	}
}

/**
 * @brief Handles the special case where only one philosopher is present.
 * Prints the fork pickup and waits for the philosopher to die from starvation.
 * @param av The argument vector for timing values.
 */
void	print_one_dead(char **av)
{
	if (ft_atol(av[4]) > 0)
	{
		printf("0 1 has taken a fork\n");
		while (usleep(ft_atol(av[2]) * 1000))
			;
	}
	printf("%s 1 died\n", av[2]);
}
