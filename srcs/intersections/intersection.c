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

t_ray	*ft_create_ray(t_tuple *origin, t_tuple *direction)
{
	t_ray	*ray;

	ray = malloc(sizeof(t_ray));
	if (!ray)
		return (NULL);
	ray->origin = origin;
	ray->direction = direction;
	return (ray);
}

t_tuple *ft_ray_point_distance(t_ray *ray, double t)
{
	t_tuple	*point;
	t_tuple	*scaled;

	if (!ray)
		return (NULL);
	scaled = ft_vector_by_scalar_multiplication(ray->direction, t);
	if (!scaled)
		return (NULL);
	point = ft_tuples_addition(ray->origin, scaled);
	free(scaled);
	return (point);
}


t_intersection	*ft_add_dist(t_world *world,
	t_intersection *intersection, double distance)
{
	if (world && intersection)
		return (intersection->distance_to_camera = distance, intersection);
	return (NULL);
}

t_intersection	*ft_closest_intersection(t_intersection *i1, t_intersection *i2,
	t_intersection *i3)
{
	double	min;
	t_intersection	*closest;

	min = DBL_MAX;
	closest = i1;
	if (i1 && i1->distance_to_camera >= 0 && i1->distance_to_camera < min)
		min = i1->distance_to_camera;
	if (i2 && i2->distance_to_camera >= 0 && i2->distance_to_camera < min)
	{
		min = i2->distance_to_camera;
		closest = i2;
	}
	if (i3 && i3->distance_to_camera >= 0 && i3->distance_to_camera < min)
	{
		min = i3->distance_to_camera;
		closest = i3;
	}
	if (closest == i1)
		return (ft_free_intersection(i2), ft_free_intersection(i3), i1);
	if (closest == i2)
		return (ft_free_intersection(i1), ft_free_intersection(i3), i2);
	return (ft_free_intersection(i1), ft_free_intersection(i2), i3);
}

t_intersection	*ft_intersection(t_world *world, t_ray *ray)
{
	t_intersection	*pl_intersection;
	t_intersection	*sp_intersection;
	t_intersection	*cy_intersection;

	if (!world || !ray)
		return (NULL);
	pl_intersection = ft_ray_planes_intersection(world, ray);
	sp_intersection = ft_ray_spheres_intersection(world, ray);
	cy_intersection = ft_ray_cylinders_intersection(world, ray);
	return (ft_closest_intersection(pl_intersection, sp_intersection,
			cy_intersection));
}
