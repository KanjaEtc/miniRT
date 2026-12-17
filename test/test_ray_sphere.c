#include "../include/header.h"
# include <criterion/criterion.h>

static t_world	make_single_sphere_world(t_sphere *sphere)
{
	t_world	world;

	ft_bzero(&world, sizeof(t_world));
	sphere->next = NULL;
	world.spheres = sphere;
	return (world);
}

Test(rays, create_ray)
{
    t_tuple *origin = ft_point_creator(1, 2, 3);
    t_tuple *direction = ft_vector_creator(4, 5, 6);
    t_ray *ray = ft_create_ray(origin, direction);

    cr_assert(ray != NULL);
    cr_assert(ray->origin == origin);
    cr_assert(ray->direction == direction);

    free(ray);
}

Test(rays, ray_point)
{
    t_tuple *origin = ft_point_creator(1, 2, 3);
    t_tuple *direction = ft_vector_creator(4, 5, 6);
    t_ray *ray = ft_create_ray(origin, direction);
    double t = 2.5;
    
    t_tuple *point = ft_ray_point_distance(ray, t);

    cr_assert(point != NULL);
    cr_assert(point->x == origin->x + direction->x * t);
    cr_assert(point->y == origin->y + direction->y * t);
    cr_assert(point->z == origin->z + direction->z * t);

    free(point);
    free(ray);
}

Test(rays, ray_point_negative_t_and_null)
{
	t_tuple	*origin = ft_point_creator(2, 3, 4);
	t_tuple	*direction = ft_vector_creator(1, 0, 0);
	t_ray	*ray = ft_create_ray(origin, direction);
	t_tuple	*back = ft_ray_point_distance(ray, -1.0);

	cr_assert(ft_ray_point_distance(NULL, 2.0) == NULL);
	cr_assert(back != NULL);
	cr_assert_eq(back->x, 1.0);
	cr_assert_eq(back->y, 3.0);
	cr_assert_eq(back->z, 4.0);

	free(back);
	free(origin);
	free(direction);
	free(ray);
}

Test(rays, create_sphere)
{
    t_tuple *center = ft_point_creator(0, 0, 0);
    double radius = 1.0;
    t_sphere *sphere = create_sphere(center, radius);

    cr_assert(sphere != NULL);
    cr_assert(sphere->center == center);
    cr_assert(sphere->diameter == radius * 2);

    free(sphere);
}

Test(rays, sphere_intersection_values_hit)
{
	t_tuple		*center = ft_point_creator(0, 0, 0);
	t_sphere	*sphere = create_sphere(center, 1.0);
	t_tuple		*origin = ft_point_creator(0, 0, -5);
	t_tuple		*direction = ft_vector_creator(0, 0, 1);
	t_ray		*ray = ft_create_ray(origin, direction);
	double		t1 = 0.0;
	double		t2 = 0.0;

	cr_assert_eq(sphere_intersection_values(sphere, ray, &t1, &t2), 1);
	cr_assert_eq(t1, 4.0);
	cr_assert_eq(t2, 6.0);

	free(center);
	free(sphere);
	free(origin);
	free(direction);
	free(ray);
}

Test(rays, sphere_intersection_values_miss)
{
	t_tuple		*center = ft_point_creator(0, 0, 0);
	t_sphere	*sphere = create_sphere(center, 1.0);
	t_tuple		*origin = ft_point_creator(0, 0, -5);
	t_tuple		*direction = ft_vector_creator(0, 1, 0);
	t_ray		*ray = ft_create_ray(origin, direction);
	double		t1 = 0.0;
	double		t2 = 0.0;

	cr_assert_eq(sphere_intersection_values(sphere, ray, &t1, &t2), 0);

	free(center);
	free(sphere);
	free(origin);
	free(direction);
	free(ray);
}

Test(rays, sphere_intersection_values_tangent)
{
	t_tuple		*center = ft_point_creator(0, 0, 0);
	t_sphere	*sphere = create_sphere(center, 1.0);
	t_tuple		*origin = ft_point_creator(0, 1, -5);
	t_tuple		*direction = ft_vector_creator(0, 0, 1);
	t_ray		*ray = ft_create_ray(origin, direction);
	double		t1 = 0.0;
	double		t2 = 0.0;

	cr_assert_eq(sphere_intersection_values(sphere, ray, &t1, &t2), 1);
	cr_assert_eq(t1, 5.0);
	cr_assert_eq(t2, 5.0);

	free(center);
	free(sphere);
	free(origin);
	free(direction);
	free(ray);
}

Test(rays, ft_ray_spheres_intersection_hit)
{
	t_tuple			*center = ft_point_creator(0, 0, 0);
	t_sphere		*sphere = create_sphere(center, 1.0);
	t_world			world = make_single_sphere_world(sphere);
	t_tuple			*origin = ft_point_creator(0, 0, -5);
	t_tuple			*direction = ft_vector_creator(0, 0, 1);
	t_ray			*ray = ft_create_ray(origin, direction);
	t_intersection	*hit = ft_ray_spheres_intersection(&world, ray);

	cr_assert(hit != NULL);
	cr_assert_eq(hit->object, (t_object *)sphere);
	cr_assert_eq(hit->distance_to_origin, 4.0);
	cr_assert(hit->coordinates != NULL);
	cr_assert_eq(hit->coordinates->z, -1.0);

	free(hit->coordinates);
	free(hit);
	free(center);
	free(sphere);
	free(origin);
	free(direction);
	free(ray);
}

Test(rays, ft_ray_spheres_intersection_miss)
{
	t_tuple			*center = ft_point_creator(0, 0, 0);
	t_sphere		*sphere = create_sphere(center, 1.0);
	t_world			world = make_single_sphere_world(sphere);
	t_tuple			*origin = ft_point_creator(0, 2, -5);
	t_tuple			*direction = ft_vector_creator(0, 0, 1);
	t_ray			*ray = ft_create_ray(origin, direction);
	t_intersection	*hit = ft_ray_spheres_intersection(&world, ray);

	cr_assert(hit == NULL);

	free(center);
	free(sphere);
	free(origin);
	free(direction);
	free(ray);
}