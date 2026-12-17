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

t_intersection	*ft_init_intersection_pl(t_tuple *point, t_plane *plane)
{
	t_intersection	*intersection;

	intersection = malloc(sizeof(t_intersection));
	if (!intersection)
		return (NULL);
	intersection->object = malloc(sizeof(t_object));
	if (!intersection->object)
		return (free(intersection), NULL);
	intersection->object->axis = NULL;
	intersection->object->bottom_cap = 0;
	intersection->object->upper_cap = 0;
	intersection->object->color = plane->color;
	intersection->object->coordinates = plane->point;
	intersection->object->identifier = "pl";
	intersection->object->radius = 0;
	intersection->object->normal = plane->normal;
	intersection->color = NULL;
	intersection->coordinates = point;
	return (intersection);
}

	// 	Pour trouver le point d'intersection P(t) :

	// 					t = (Q - O).N / D.N
	// Ou :
	// - Q est un point appartenant au plan (donne dans la map)
	// - O = coordonnees de l'origine du rayon
	// - n = vecteur normal du plan (donne dans la map)
	// - D = vecteur directeur du rayon

t_tuple	*ft_find_point_coordinates(t_ray *ray, double distance)
{
	t_tuple	*tmp_vector;
	t_tuple	*point;

	tmp_vector = ft_vector_by_scalar_multiplication(ray->direction, distance);
	point = ft_tuples_addition(ray->origin, tmp_vector);
	free(tmp_vector);
	return (point);
}

t_intersection	*ft_check_plane_intersection(t_world *world, t_ray *ray,
	t_plane *plane)
{
	t_tuple	*point;
	t_tuple	*plane_random_vector;
	double	scalar;
	double	distance;

	scalar = ft_dot_product(ray->direction, plane->normal);
	if (!scalar)
		return (NULL);
	plane_random_vector = ft_tuples_subtraction(plane->point, ray->origin);
	distance = ft_dot_product(plane_random_vector, plane->normal) / scalar;
	free(plane_random_vector);
	if (distance < 0)
		return (NULL);
	if (distance == 0)
		return (NULL);
	point = ft_find_point_coordinates(ray, distance);
	return (ft_add_dist(world, ft_init_intersection_pl(point, plane),
			distance));
}

t_intersection	*ft_ray_planes_intersection(t_world *world, t_ray *ray)
{
	t_intersection	*intersection;
	t_intersection	*tmp_intersection;
	t_plane			*tmp_plane;
	double			min_distance;

	intersection = NULL;
	min_distance = -1;
	tmp_plane = world->planes;
	while (tmp_plane)
	{
		tmp_intersection = ft_check_plane_intersection(world, ray, tmp_plane);
		if (tmp_intersection && (min_distance == -1
				|| tmp_intersection->distance_to_origin < min_distance))
		{
			min_distance = tmp_intersection->distance_to_origin;
			ft_free_intersection(intersection);
			intersection = ft_init_intersection_pl(
					tmp_intersection->coordinates, tmp_plane);
		}
		free(tmp_intersection);
		tmp_plane = tmp_plane->next;
	}
	return (intersection);
}
