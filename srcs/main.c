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

// int	main(int argc, char **argv)
// {
// 	t_world	*world;
// 	t_intersection *intersection;
// 	t_ray *ray;
// 	t_tuple *color;

// 	if (argc != 2)
// 		return (1);
// 	world = ft_parser(argv[1]);
// 	if (!world)
// 		return (1);
// 	ray = ft_create_ray(world->camera->origin, world->camera->normal);
// 	intersection = ft_intersection(world, ray);
// 	if (!intersection)
// 		return (printf("intersection est NULL\n"), ft_free_world(world), 1);
// 	color = ft_color_at_a_point(world, intersection);
// 	if (!color)
// 		printf("color est null\n");
// 	else
// 		printf("color = %f %f %f\n", color->x, color->y, color->z);
// 	// ft_display_world(world);
// 	free(color);
// 	ft_free_intersection(intersection);
// 	ft_free_world(world);
// }
