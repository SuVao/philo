/* ************************************************************************** */
/* */
/* :::      ::::::::   */
/* checks.c                                           :+:      :+:    :+:   */
/* +:+ +:+         +:+     */
/* By: pesilva- <pesilva-@student.42lisboa.com    +#+  +:+       +#+        */
/* +#+#+#+#+#+   +#+           */
/* Created: 2025/01/25 19:06:31 by pesilva-          #+#    #+#             */
/* Updated: 2025/02/08 11:45:00 by pesilva-         ###   ########.fr       */
/* */
/* ************************************************************************** */

#include "../inc/philosophers.h"

/**
 * @brief Validates simulation time parameters.
 * According to requirements, values below 60ms may lead to unstable results.
 * @param table Pointer to the global table structure.
 * @return true if all times are >= 60ms, false otherwise.
 */
bool	ft_check_time(t_table *table)
{
	if (table->time_to_die <= 59)
	{
		printf("Error: time to die must be at least 60\n");
		return (false);
	}
	if (table->time_to_eat <= 59)
	{
		printf("Error: time to eat must be at least 60\n");
		return (false);
	}
	if (table->time_to_sleep <= 59)
	{
		printf("Error: time to sleep must be at least 60\n");
		return (false);
	}
	return (true);
}

/**
 * @brief Checks if any argument string is null or empty.
 * @param av Null-terminated array of argument strings.
 * @return true if arguments are valid, false if a null argument is found.
 */
bool	check_av(char **av)
{
	int	i;

	i = 0;
	while (av[i])
	{
		if (av[i] == 0)
		{
			printf("Void argument\n");
			return (false);
		}
		i++;
	}
	return (true);
}

/**
 * @brief Validates that all input arguments are purely numeric.
 * @param av Array of argument strings.
 * @return 0 on success, 1 if a non-digit character is found.
 */
int	check_args(char **av)
{
	int	i;
	int	j;

	i = 1;
	while (av[i])
	{
		j = 0;
		if (av[i] == NULL)
			return (1);
		while (av[i][j])
		{
			if (!is_digit(av[i][j]))
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

/**
 * @brief Verifies if the philosopher count is within the supported range.
 * @param table Pointer to the global table structure.
 * @return true if count is between 1 and 200, false otherwise.
 */
bool	ft_check_philo_nr(t_table *table)
{
	if (table->nr_philo < 1 || table->nr_philo > 200)
	{
		printf("Invalid number of philos\n");
		return (false);
	}
	return (true);
}

/**
 * @brief Safely logs the thinking state of a philosopher.
 * Uses a mutex-protected getter to retrieve the philosopher's ID.
 * @param philo Pointer to the philosopher structure.
 * @param time Current simulation timestamp.
 */
void	ft_think(t_philo *philo, long time)
{
	int	id;

	id = ft_get_int(&philo->philo_mute, &philo->philo_id);
	printf("%ld %d is thinking\n", time, id);
}