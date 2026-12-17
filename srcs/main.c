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
	t_raytracer *raytracer;
	// t_intersection *intersection;
	// t_ray *ray;
	// t_tuple *color;
	// 

	if (argc != 2)
		return (printf("Usage: %s <scene.rt>\n", argv[0]), 1);
	raytracer = malloc(sizeof(t_raytracer));
	if (!raytracer)
		return (printf("Failed to allocate memory for raytracer.\n"), 1);
	raytracer->world = ft_parser(argv[1]);
	if (!raytracer->world)
	{
		printf("Failed to parse world. Please check your scene file.\n");
		return (ft_free_world(raytracer->world), free(raytracer), 1);
	}
	// if (open_window(raytracer))
	// 	return (free(raytracer), ft_free_world(raytracer->world), 1);
	// ray = ft_create_ray(raytracer->world->camera->origin, raytracer->world->camera->normal);
	// intersection = ft_intersection(raytracer->world, ray);
	// if (!intersection)
	// 	printf("intersection est NULL\n");
	// else
	// {
	// 	color = ft_color_at_a_point(raytracer->world, intersection);
	// 	if (!color)
	// 		printf("color est null\n");
	// 	else
	// 		printf("color = %f %f %f\n", color->x, color->y, color->z);
	// 	free(color);
	// 	ft_free_intersection(intersection);
	// }
	// free(ray);
	open_window(raytracer);
	int i = 0;
	while (i <= 1000)
	{
		mlx_pixel_put(raytracer->mlx, raytracer->window, i, 100, 0xFF0800);
		i++;
	}

	mlx_loop(raytracer->mlx);
	mlx_destroy_window(raytracer->mlx, raytracer->window);
	mlx_destroy_display(raytracer->mlx);
	free(raytracer->mlx);
	ft_free_world(raytracer->world);
	free(raytracer);
	return (0);
}
