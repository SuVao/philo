/* ************************************************************************** */
/* */
/* :::      ::::::::   */
/* math_utils.c                                       :+:      :+:    :+:   */
/* +:+ +:+         +:+     */
/* By: pesilva- <pesilva-@student.42lisboa.com    +#+  +:+       +#+        */
/* +#+#+#+#+#+   +#+           */
/* Created: 2025/01/25 19:17:23 by pesilva-          #+#    #+#             */
/* Updated: 2025/02/08 18:30:00 by pesilva-         ###   ########.fr       */
/* */
/* ************************************************************************** */

#include "../inc/philosophers.h"

/**
 * @brief Checks if a character is a numeric digit.
 * @param c The character to check.
 * @return 1 if the character is a digit, 0 otherwise.
 */
int	is_digit(char c)
{
	return (c <= '9' && c >= '0');
}

/**
 * @brief Converts a string to a long integer.
 * Handles whitespaces, signs, and numeric conversion.
 * @param s The string to convert.
 * @return The converted long integer value.
 */
long	ft_atol(char *s)
{
	int		i;
	int		sign;
	long	res;

	i = 0;
	sign = 1;
	res = 0;
	while (s[i] == 32 || (s[i] >= 9 && s[i] <= 13))
		i++;
	if (s[i] == '-' || s[i] == '+')
	{
		if (s[i] == '-')
			sign *= -1;
		i++;
	}
	while (s[i] >= '0' && s[i] <= '9')
		res = res * 10 + (s[i++] - '0');
	return (sign * res);
}

/**
 * @brief Improved sleep function for higher precision.
 * Unlike standard usleep, this version breaks the wait into small 
 * chunks (100 microseconds) and constantly checks if the simulation 
 * has been stopped, ensuring threads terminate promptly.
 * @param milliseconds The total duration to sleep in ms.
 * @param table Pointer to the global table for status checking.
 * @return 0 upon completion.
 */
int	ft_usleep(long milliseconds, t_table *table)
{
	long	start;

	start = get_current_time(table);
	while ((get_current_time(table) - start) < milliseconds)
	{
		if (ft_get_bool(&table->table_mute, &table->stop_simulation))
			break ;
		usleep(100);
	}
	return (0);
}

/**
 * @brief Calculates the current timestamp relative to the simulation start.
 * Uses gettimeofday to fetch the system clock and converts it to milliseconds.
 * @param table Pointer to the global structure containing start_time.
 * @return The elapsed time in milliseconds since the simulation began.
 */
long	get_current_time(t_table *table)
{
	struct timeval	time;
	long			current_ms;

	gettimeofday(&time, NULL);
	current_ms = (time.tv_sec * 1000) + (time.tv_usec / 1000);
	return (current_ms - ft_get_long(&table->table_mute, &table->start_time));
}