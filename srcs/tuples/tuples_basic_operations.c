/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tuples_basic_operations.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adbarth <adbarth@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/08 11:44:16 by adbarth           #+#    #+#             */
/*   Updated: 2026/09/08 11:44:18 by adbarth          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/header.h"

// proteger contre DOUBLE_MAX

t_tuple	*ft_tuples_addition(t_tuple *t1, t_tuple *t2)
{
	t_tuple	*result;

	if (!t1 || !t2 || (ft_is_a_point(t1) && ft_is_a_point(t2)))
		return (NULL);
	if (DBL_MAX - t1->x < t2->x
		|| DBL_MAX - t1->y < t2->y
		|| DBL_MAX - t1->z < t2->z)
		return (NULL);
	result = malloc(sizeof(t_tuple));
	if (!result)
		return (NULL);
	result->x = t1->x + t2->x;
	result->y = t1->y + t2->y;
	result->z = t1->z + t2->z;
	result->w = t1->w + t2->w;
	return (result);
}

t_tuple	*ft_tuples_subtraction(t_tuple *t1, t_tuple *t2)
{
	t_tuple	*result;

	if (!t1 || !t2 || (ft_is_a_vector(t1) && ft_is_a_point(t2)))
		return (NULL);
	result = malloc(sizeof(t_tuple));
	if (!result)
		return (NULL);
	result->x = t1->x - t2->x;
	result->y = t1->y - t2->y;
	result->z = t1->z - t2->z;
	result->w = t1->w - t2->w;
	return (result);
}

t_tuple	*ft_tuple_opposite(t_tuple *t)
{
	t_tuple	*opposite;

	if (!t || !ft_is_a_vector(t))
		return (NULL);
	opposite = malloc(sizeof(t_tuple));
	if (!opposite)
		return (NULL);
	opposite->x = -t->x;
	opposite->y = -t->y;
	opposite->z = -t->z;
	opposite->w = 0;
	return (opposite);
}

t_tuple	*ft_vector_by_scalar_multiplication(t_tuple *vector, double scalar)
{
	if (!vector || !ft_is_a_vector(vector))
		return (NULL);
	return (ft_vector_creator(vector->x * scalar, vector->y * scalar,
			vector->z * scalar));
}

t_tuple	*ft_vector_by_scalar_division(t_tuple *vector, double scalar)
{
	t_tuple	*result;

	if (!vector || !ft_is_a_vector(vector) || scalar == 0)
		return (NULL);
	result = malloc(sizeof(t_tuple));
	if (!result)
		return (NULL);
	result->x = vector->x / scalar;
	result->y = vector->y / scalar;
	result->z = vector->z / scalar;
	result->w = 0;
	return (result);
}
