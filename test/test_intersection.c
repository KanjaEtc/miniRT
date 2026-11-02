#include "../include/header.h"
# include <criterion/criterion.h>

Test(intersection, camera_to_plane)
{
	t_world *world = ft_parser("maps/test_phong_valid.rt");
	cr_assert(world);
	t_ray *camera_ray = ft_create_ray(world->camera->origin, world->camera->normal);
	t_tuple *correct_point_coordinates_camera = ft_point_creator(5, 0, 0);

	t_intersection *camera_plane_intersection = ft_intersection(world, camera_ray);
	cr_assert(camera_plane_intersection);
	cr_assert(ft_points_equality(camera_plane_intersection->coordinates,
		correct_point_coordinates_camera));
	
	cr_assert_null(ft_intersection(NULL, camera_ray));
	cr_assert_null(ft_intersection(world, NULL));
	cr_assert_null(ft_intersection(NULL, NULL));
}
