/* ************************************************************************** */
/* */
/* :::      ::::::::   */
/* philo.c                                            :+:      :+:    :+:   */
/* +:+ +:+         +:+     */
/* By: pesilva- <pesilva-@student.42lisboa.com    +#+  +:+       +#+        */
/* +#+#+#+#+#+   +#+           */
/* Created: 2025/01/25 19:04:50 by pesilva-          #+#    #+#             */
/* Updated: 2025/02/08 18:45:00 by pesilva-         ###   ########.fr       */
/* */
/* ************************************************************************** */

#include "../inc/philosophers.h"

/**
 * @brief Validates the table configuration parameters.
 * Checks the number of philosophers, time constraints, and specific 
 * timing logic (ft_timez) to ensure the simulation is viable.
 * @param table Pointer to the global table structure.
 * @param av Original argument vector (unused here but kept for context).
 * @return true if configuration is valid, false otherwise (frees table on error).
 */
static bool	checks_table(t_table *table, char **av)
{
	(void)av;
	if (!ft_check_philo_nr(table) || !ft_check_time(table) || \
		!ft_timez(table->time_to_die, \
		table->time_to_sleep, table->time_to_eat))
	{
		free(table);
		return (false);
	}
	return (true);
}

/**
 * @brief Links allocated arrays to the main table structure.
 * @param table Double pointer to the table for assignment.
 * @param philo Pointer to the allocated philosopher array.
 * @param forks Pointer to the allocated fork array.
 */
static void	assigning(t_table **table, t_philo **philo, t_fork **forks)
{
	(*table)->philos = *philo;
	(*table)->forks = *forks;
}

/**
 * @brief Orchestrates the initialization sequence of the simulation.
 * 1. Validates raw arguments.
 * 2. Initializes the table, forks, and philosophers.
 * 3. Starts the thread simulation.
 * 4. Cleans up all resources at the end.
 * @param av The argument vector from main.
 */
void	init_philo_opc(char **av)
{
	t_table	*table;
	t_philo	*philo;
	t_fork	*forks_table;

	table = NULL;
	philo = NULL;
	forks_table = NULL;
	if (check_args(av) == 1 || !check_av(av))
	{
		printf("Error: wrong arguments\n");
		return ;
	}
	init_table(av, &table);
	if (!checks_table(table, av))
		return ;
	puting_the_forks_on_the_table(table, &forks_table);
	assigning(&table, &philo, &forks_table);
	seating_the_gentlemans(table, &philo);
	mutex_threads(table, philo);
	washing_dishes(table);
}

/**
 * @brief Main entry point for the Philosophers project.
 * Validates the number of arguments and checks the optional meal count.
 * Launches the initialization and routine logic.
 * @param ac Argument count.
 * @param av Argument vector.
 * @return 0 on success, 1 on error.
 */
int	main(int ac, char **av)
{
	if (ac != 5 && ac != 6)
	{
		printf("Error: Wrong number of arguments!\n");
		return (1);
	}
	if (av[5] && ft_atol(av[5]) <= 0)
	{
		printf("Error: number of meals must be greater than 0\n");
		return (1);
	}
	init_philo_opc(av);
	return (0);
}