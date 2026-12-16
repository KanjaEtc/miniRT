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

static void check_t(double t, t_sphere *sp, double *best_t, t_sphere **best_sp)
{
	if (t > 0 && t < *best_t)
	{
		*best_t = t;
		*best_sp = sp;
	}
}

static t_intersection	*build_sphere_hit(t_world *world, t_ray *ray,
	t_sphere *best_sp, double best_t)
{
	t_intersection	*hit;

	if (!best_sp)
		return (NULL);
	hit = ft_calloc(1, sizeof(t_intersection));
	if (!hit)
		return (NULL);
	hit->object = (t_object *)best_sp;
	hit->coordinates = ft_ray_point_distance(ray, best_t);
	if (!hit->coordinates)
		return (free(hit), NULL);
	return (ft_add_dist(world, hit, best_t));
}

t_intersection	*ft_ray_spheres_intersection(t_world *world, t_ray *ray)
{
	t_sphere	*sp;
	t_sphere	*best_sp;
	double		best_t;
	double		t[2];

	if (!world || !ray)
		return (NULL);
	sp = world->spheres;
	best_sp = NULL;
	best_t = DBL_MAX;
	while (sp)
	{
		if (sphere_intersection_values(sp, ray, &t[0], &t[1]))
		{
			check_t(t[0], sp, &best_t, &best_sp);
			check_t(t[1], sp, &best_t, &best_sp);
		}
		sp = sp->next;
	}
	return (build_sphere_hit(world, ray, best_sp, best_t));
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

int	sphere_intersection_values(t_sphere *sphere, t_ray *ray,
		double *t1, double *t2)
{
	t_tuple	origin_to_center;
	double	a;
	double	b;
	double	c;
	double	discriminant_value;
	double	sqrt_discriminant;

	if (!sphere || !sphere->center || !ray || !ray->origin
		|| !ray->direction || !t1 || !t2)
		return (0);
	origin_to_center.x = ray->origin->x - sphere->center->x;
	origin_to_center.y = ray->origin->y - sphere->center->y;
	origin_to_center.z = ray->origin->z - sphere->center->z;
	origin_to_center.w = 0;
	a = ft_dot_product(ray->direction, ray->direction);
	b = 2 * ft_dot_product(ray->direction, &origin_to_center);
	c = ft_dot_product(&origin_to_center, &origin_to_center)
		- (sphere->diameter / 2) * (sphere->diameter / 2);
	discriminant_value = b * b - 4 * a * c;
	if (discriminant_value < 0)
		return (0);
	sqrt_discriminant = sqrt(discriminant_value);
	*t1 = (-b - sqrt_discriminant) / (2 * a);
	*t2 = (-b + sqrt_discriminant) / (2 * a);
	return (1);
}
