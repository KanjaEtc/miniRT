#include "../include/header.h"
# include <criterion/criterion.h>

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

Test(rays, ray_point_bad_arguments)
{
    t_tuple *origin = ft_point_creator(1, 2, 3);
    t_tuple *direction = ft_vector_creator(4, 5, 6);
    t_ray *ray = ft_create_ray(origin, direction);
    double t = 2.0;

    cr_assert(ft_ray_point_distance(NULL, t) == NULL);
    cr_assert(ft_ray_point_distance(ray, -1) == NULL);

    free(ray);
}

Test(rays, create_sphere)
{
    t_tuple *center = ft_point_creator(0, 0, 0);
    double diameter = 2.0;
    t_sphere *sphere = create_sphere(center, diameter);

    cr_assert(sphere != NULL);
    cr_assert(sphere->center == center);
    cr_assert(sphere->diameter == diameter);

    free(sphere);
}

Test(rays, discriminant)
{
    t_tuple *center = ft_point_creator(0, 0, 0);
    double radius = 1.0;
    t_sphere *sphere = create_sphere(center, radius);

    t_tuple *origin = ft_point_creator(0, 0, -5);
    t_tuple *direction = ft_vector_creator(0, 0, 1);
    t_ray *ray = ft_create_ray(origin, direction);

    int result = discriminant(sphere, ray);

    cr_assert(result == 1);

    free(sphere);
    free(ray);
}

Test(rays, discriminant_no_intersection)
{
    t_tuple *center = ft_point_creator(0, 0, 0);
    double radius = 1.0;
    t_sphere *sphere = create_sphere(center, radius);

    t_tuple *origin = ft_point_creator(0, 0, -5);
    t_tuple *direction = ft_vector_creator(0, 1, 0);
    t_ray *ray = ft_create_ray(origin, direction);

    int result = discriminant(sphere, ray);

    cr_assert(result == 0);

    free(sphere);
    free(ray);
}