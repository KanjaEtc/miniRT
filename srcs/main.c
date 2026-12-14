/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adbarth <adbarth@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/28 12:27:01 by adbarth           #+#    #+#             */
/*   Updated: 2026/09/28 12:27:04 by adbarth          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

int	main(int argc, char **argv)
{
	t_world	*world;
	// t_intersection *intersection;
	// t_ray *ray;
	// t_tuple *color;
	// t_raytracer *raytracer;

	if (argc != 2)
		return (printf("Usage: %s <scene.rt>\n", argv[0]), 1);
	world = ft_parser(argv[1]);
	if (!world)
		return (printf("Failed to parse world. Please check your scene file.\n"), 1);
	// raytracer = malloc(sizeof(t_raytracer));
	// if (!raytracer)
	// 	return (ft_free_world(world), 1);
	// raytracer->world = world;
	// if (open_window(raytracer))
	// 	return (free(raytracer), ft_free_world(world), 1);
	// ray = ft_create_ray(world->camera->origin, world->camera->normal);
	// intersection = ft_intersection(world, ray);
	// if (!intersection)
	// 	printf("intersection est NULL\n");
	// else
	// {
	// 	color = ft_color_at_a_point(world, intersection);
	// 	if (!color)
	// 		printf("color est null\n");
	// 	else
	// 		printf("color = %f %f %f\n", color->x, color->y, color->z);
	// 	free(color);
	// 	ft_free_intersection(intersection);
	// }
	// free(ray);
	// mlx_loop(raytracer->mlx);
	// mlx_destroy_window(raytracer->mlx, raytracer->window);
	// mlx_destroy_display(raytracer->mlx);
	// free(raytracer->mlx);
	// free(raytracer);
	printf("Test passed\n");
	ft_free_world(world);
	return (0);
}
