#include "../include/header.h"
# include <criterion/criterion.h>

Test(light, phong_model)
{
	t_world *world = ft_parser("maps/test_phong_valid.rt");
	t_ray *ray = ft_create_ray(world->camera->origin, world->camera->normal);
	t_intersection *intersection = ft_intersection(world, ray);
	t_tuple *color = ft_color_at_a_point(world, intersection);
	t_tuple *correct = ft_color_creator(7.413537, 106.074848, 0.000000);

	cr_assert(ft_colors_equality(color, correct));
}
