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
	int		closest;

	min = -1;
	closest = 1;
	if (i1)
		min = i1->distance_to_camera;
	if (i2 && i2->distance_to_camera < min)
	{
		min = i2->distance_to_camera;
		closest = 2;
	}
	if (i3 && i3->distance_to_camera < min)
	{
		min = i3->distance_to_camera;
		closest = 3;
	}
	if (closest == 1)
		return (ft_free_intersection(i2), ft_free_intersection(i3), i1);
	if (closest == 2)
		return (ft_free_intersection(i1), ft_free_intersection(i3), i2);
	return (ft_free_intersection(i1), ft_free_intersection(i1), i3);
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
