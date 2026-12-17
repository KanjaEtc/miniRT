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
	t_canvas	*canvas;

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
	
	canvas = ft_canvas_creator(1900, 1000);
	ft_minirt(raytracer, canvas, raytracer->world->camera->origin);
	// if (open_window(raytracer))
	// 	return (free(raytracer), ft_free_world(raytracer->world), 1);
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
	free(canvas);
	free(raytracer);
	return (0);
}
