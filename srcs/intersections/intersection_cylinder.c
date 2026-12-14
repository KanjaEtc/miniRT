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

static t_intersection	*ft_init_intersection_cy(t_tuple *point,
	t_cylinder *cylinder)
{
	t_intersection	*intersection;

	intersection = malloc(sizeof(t_intersection));
	if (!intersection)
		return (NULL);
	intersection->object = malloc(sizeof(t_object));
	if (!intersection->object)
		return (free(intersection), NULL);
	intersection->object->axis = cylinder->axis;
	intersection->object->bottom_cap = 0;
	intersection->object->upper_cap = 0;
	intersection->object->color = cylinder->color;
	intersection->object->coordinates = cylinder->center;
	intersection->object->identifier = "cy";
	intersection->object->radius = cylinder->diameter / 2;
	intersection->object->normal = NULL;
	intersection->color = NULL;
	intersection->coordinates = point;
	return (intersection);
}

// h = (P - C).A
static t_intersection	*ft_finite_cylinder_intersection(t_ray *ray,
	t_cylinder *cylinder, t_tuple *v)
{
	t_tuple	*point;
	t_tuple	*point_center_vector;
	double	point_center_distance;

	point = ft_tuples_addition(ray->origin, v);
	point_center_vector = ft_tuples_subtraction(point, cylinder->center);
	point_center_distance = ft_dot_product(point_center_vector, cylinder->axis);
	free(v);
	if (point_center_distance >= -cylinder->height / 2
		&& point_center_distance <= cylinder->height / 2)
		return (ft_init_intersection_cy(point, cylinder));
	return (NULL);
}

// - a = D.D - (D.A)²
// - b = 2[(O - Q).D - ((O - Q).A)(D.A)]
// - c = (O - Q).(O - Q) - ((O - Q).A)² - R²
static double	ft_helper_infinite_cylinder_intersection(t_ray *ray,
	t_cylinder *cylinder, double *b, double *c)
{
	t_tuple	*tmp_vector;
	double	a;

	a = ft_dot_product(ray->direction, ray->direction)
		- pow(ft_dot_product(ray->direction, cylinder->axis), 2);
	if (!a)
		return (0);
	tmp_vector = ft_tuples_subtraction(ray->origin, cylinder->center);
	*b = ft_dot_product(tmp_vector, ray->direction)
		- ft_dot_product(tmp_vector, cylinder->axis)
		* ft_dot_product(ray->direction, cylinder->axis);
	*b *= 2;
	*c = ft_dot_product(tmp_vector, tmp_vector)
		- pow(ft_dot_product(tmp_vector, cylinder->axis), 2)
		- pow(cylinder->diameter / 2, 2);
	free(tmp_vector);
	return (a);
}

static t_intersection	*ft_infinite_cylinder_intersection(t_world *world,
	t_ray *ray,	t_cylinder *cylinder)
{
	double			a;
	double			b;
	double			c;
	t_intersection	*i1;
	t_intersection	*i2;

	a = ft_helper_infinite_cylinder_intersection(ray, cylinder, &b, &c);
	if (!a || pow(b, 2) - 4 * a * c < 0)
		return (NULL);
	if (pow(b, 2) - 4 * a * c == 0)
	{
		i1 = ft_finite_cylinder_intersection(ray, cylinder,
				ft_vector_by_scalar_multiplication(ray->direction, -b / 2 * a));
		return (ft_add_dist(world, i1, -b / 2 * a));
	}
	i1 = ft_finite_cylinder_intersection(ray, cylinder,
			ft_vector_by_scalar_multiplication(ray->direction,
				(-b + sqrt(pow(b, 2) - 4 * a * c)) / 2 * a));
	i2 = ft_finite_cylinder_intersection(ray, cylinder,
			ft_vector_by_scalar_multiplication(ray->direction,
				(-b - sqrt(pow(b, 2) - 4 * a * c)) / 2 * a));
	i1 = ft_add_dist(world, i1, (-b + sqrt(pow(b, 2) - 4 * a * c)) / 2 * a);
	i2 = ft_add_dist(world, i2, (-b - sqrt(pow(b, 2) - 4 * a * c)) / 2 * a);
	return (ft_closest_intersection(i1, i2, NULL));
}

t_intersection	*ft_ray_cylinders_intersection(t_world *world, t_ray *ray)
{
	t_cylinder		*tmp_cylinder;
	t_intersection	*intersection;
	t_intersection	*tmp_intersection;
	double			min_distance;

	intersection = NULL;
	min_distance = -1;
	tmp_cylinder = world->cylinders;
	while (tmp_cylinder)
	{
		tmp_intersection = ft_infinite_cylinder_intersection(world, ray,
				tmp_cylinder);
		if (tmp_intersection && tmp_intersection->distance_to_camera
			< min_distance)
		{
			min_distance = tmp_intersection->distance_to_camera;
			ft_free_intersection(intersection);
			intersection = tmp_intersection;
		}
		free(tmp_intersection);
		tmp_cylinder = tmp_cylinder->next;
	}
	return (intersection);
}
