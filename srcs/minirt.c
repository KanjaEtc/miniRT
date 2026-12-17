/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   matrix_operations.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adbarth <adbarth@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/08 11:43:56 by adbarth           #+#    #+#             */
/*   Updated: 2026/09/08 11:43:58 by adbarth          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

// Il faut gerer les cas ou une des fonctions appelees retourne NULL
void	ft_minirt(t_raytracer *raytracer, t_canvas *canvas, t_tuple *origin)
{
	t_tuple		*point_or_color;
	t_ray		*ray;
	t_intersection	*intersection;
	int			i;
	int			j;

	i = -1;
	while (++i < canvas->width)
	{
		j = -1;
		while (++j < canvas->height)
		{
			point_or_color = ft_from_pixel_to_point(raytracer->world, canvas,
				&canvas->pixel_grid[i][j]);
			ray = ft_create_ray(origin,
				ft_points_subtraction_normal(point_or_color, origin));
			intersection = ft_intersection(raytracer->world, ray);
			free(point_or_color);
			point_or_color = ft_color_at_a_point(raytracer->world, intersection);
			ft_write_pixel_color(canvas, i, j, point_or_color);
			free(point_or_color);
			free(ray);
			free(intersection);
		}
	}
	return (1);
}
