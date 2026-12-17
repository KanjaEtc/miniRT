/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   colors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adbarth <adbarth@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/08 11:43:09 by adbarth           #+#    #+#             */
/*   Updated: 2026/09/08 11:43:13 by adbarth          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/header.h"

/* No function tested */

static t_tuple	*ft_color_at_object_point(t_world *world,
	t_intersection *intersection)
{
	t_tuple	*amb;
	t_tuple	*diff;
	// t_tuple	*spec;
	t_tuple	*tmp;
	t_tuple	*color;

	amb = ft_compute_amb(world, intersection->object);
	diff = ft_compute_diff(world, intersection);
	// spec = ft_compute_spec(world, intersection);
	tmp = ft_colors_addition(amb, diff);
	// color = ft_colors_addition(tmp, spec);
	free(amb);
	free(diff);
	// free(spec);
	// free(tmp);
	color = ft_color_by_ratio_multiplication(tmp, 255);
	free(tmp);
	return (color);
}

t_tuple	*ft_color_at_a_point(t_world *world, t_intersection *intersection)
{
	if (!world || !intersection)
		return (NULL);
	if (intersection->object)
	{
		intersection->object->normal = ft_object_intersection_normal(
				intersection);
		return (ft_color_at_object_point(world, intersection));
	}
	return (ft_color_by_ratio_multiplication(world->ambient->color,
			world->ambient->ratio));
}
