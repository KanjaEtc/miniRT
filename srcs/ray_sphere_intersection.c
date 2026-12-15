/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adbarth <adbarth@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/28 12:29:29 by adbarth           #+#    #+#             */
/*   Updated: 2026/09/28 12:29:30 by adbarth          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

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

	if (!ray || t < 0)
		return (NULL);
	point = ft_vector_by_scalar_multiplication(ray->direction, t);
	if (!point)
		return (NULL);
	point = ft_tuples_addition(ray->origin, point);
	if (!point)
		return (NULL);
	return (point);
}

t_sphere *create_sphere (t_tuple *center, double radius)
{
    t_sphere *sphere = malloc(sizeof(t_sphere));
    if (!sphere)
        return (NULL);
    sphere->center = center;
    sphere->diameter = radius * 2;
    return (sphere);
}

int discriminant(t_sphere *sphere, t_ray *ray)
{
	t_tuple *origin_to_center = ft_tuples_subtraction(ray->origin, sphere->center);
	if (!origin_to_center)
		return (0);
	double a = ft_dot_product(ray->direction, ray->direction);
	double b = 2 * ft_dot_product(ray->direction, origin_to_center);
	double c = ft_dot_product(origin_to_center, origin_to_center) - (sphere->diameter / 2) * (sphere->diameter / 2);
	double discriminant = b * b - 4 * a * c;
	return (discriminant >= 0);
}

t_intersection_list	*ray_sphere_intersect(t_sphere *sphere, t_ray *ray)
{
	t_intersection_list	*i_list;
	double a = ft_dot_product(ray->direction, ray->direction);
	double b = 2 * ft_dot_product(ray->direction, origin_to_center);
	if (discriminant(sphere, ray))
	{
		i_list = malloc(sizeof(t_intersection_list));
		if (!i_list)
			return (NULL);
		i_list->intersection = malloc(sizeof(t_intersection));
		if (!i_list->intersection)
			return (free(i_list),NULL);
		i_list->intersection->object = (t_object *)sphere;
		i_list->intersection->t_value = sqrt((-b - √(discriminant)) / (2 * a));
		i_list->intersection->next->t_value = sqrt((-b + √(discriminant)) / (2 * a));
		i_list->next = NULL;
		return (i_list);
	}
}

t_intersection *sphere_intersection(t_world *world, t_ray *ray)
{
	t_sphere *sphere = world->spheres;
	while (sphere)
	{
		if (discriminant(sphere, ray))
		{
			t_intersection *intersection = malloc(sizeof(t_intersection));
			if (!intersection)
				return (NULL);
			intersection->coordinates = ft_ray_point_distance(ray, 1.0); // Example distance
			intersection->color = sphere->color;
			intersection->distance_to_camera = 1.0; // Example distance
			intersection->object = (t_object *)sphere; // Cast to t_object
			return (intersection);
		}
		sphere = sphere->next;
	}
	return (NULL);
}