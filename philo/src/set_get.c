/* ************************************************************************** */
/* */
/* :::      ::::::::   */
/* set_get.c                                          :+:      :+:    :+:   */
/* +:+ +:+         +:+     */
/* By: pesilva- <pesilva-@student.42lisboa.com    +#+  +:+       +#+        */
/* +#+#+#+#+#+   +#+           */
/* Created: 2025/01/26 10:22:34 by pesilva-          #+#    #+#             */
/* Updated: 2025/02/08 19:00:00 by pesilva-         ###   ########.fr       */
/* */
/* ************************************************************************** */

#include "../inc/philosophers.h"

/**
 * @brief Thread-safe setter for boolean values.
 * Locks the provided mutex before updating the destination pointer.
 * @param mutex The mutex protecting the variable.
 * @param dst Pointer to the boolean variable to be updated.
 * @param val The new boolean value to set.
 */
void	ft_set_bool(pthread_mutex_t *mutex, bool *dst, bool val)
{
	ft_mutex_handler(mutex, LOCK);
	*dst = val;
	ft_mutex_handler(mutex, UNLOCK);
}

/**
 * @brief Thread-safe getter for boolean values.
 * @param mutex The mutex protecting the variable.
 * @param val Pointer to the boolean variable to read.
 * @return The current value of the boolean variable.
 */
bool	ft_get_bool(pthread_mutex_t *mutex, bool *val)
{
	bool	val_ret;

	ft_mutex_handler(mutex, LOCK);
	val_ret = *val;
	ft_mutex_handler(mutex, UNLOCK);
	return (val_ret);
}

/**
 * @brief Thread-safe getter for long integer values.
 * Useful for reading timestamps like last_meal_time or start_time.
 * @param mutex The mutex protecting the variable.
 * @param val Pointer to the long variable to read.
 * @return The current value of the long variable.
 */
long	ft_get_long(pthread_mutex_t *mutex, long *val)
{
	long	val_ret;

	ft_mutex_handler(mutex, LOCK);
	val_ret = *val;
	ft_mutex_handler(mutex, UNLOCK);
	return (val_ret);
}

/**
 * @brief Thread-safe setter for long integer values.
 * @param mutex The mutex protecting the variable.
 * @param dst Pointer to the long variable to be updated.
 * @param val The new long value to set.
 */
void	ft_set_long(pthread_mutex_t *mutex, long *dst, long val)
{
	ft_mutex_handler(mutex, LOCK);
	*dst = val;
	ft_mutex_handler(mutex, UNLOCK);
}

/**
 * @brief Thread-safe setter for integer values.
 * Used for counters like meal_count or seated_philosophers.
 * @param mutex The mutex protecting the variable.
 * @param dst Pointer to the integer variable to be updated.
 * @param val The new integer value to set.
 */
void	ft_set_int(pthread_mutex_t *mutex, int *dst, int val)
{
	ft_mutex_handler(mutex, LOCK);
	*dst = val;
	ft_mutex_handler(mutex, UNLOCK);
}