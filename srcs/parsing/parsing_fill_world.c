/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_fill_world.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adbarth <adbarth@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/28 12:28:08 by adbarth           #+#    #+#             */
/*   Updated: 2026/09/28 12:28:11 by adbarth          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/header.h"

t_camera	*ft_fill_c_struct(char *line)
{
	t_camera	*camera;
	char		**infos;

	if (!line)
		return (NULL);
	camera = ft_init_camera();
	if (!camera)
		return (NULL);
	infos = ft_split(line, "\t\n\v\f\r ,");
	if (!infos || !*infos || ft_array_length(infos) != 7
		|| !ft_check_infos_validity(infos, "C"))
		return (ft_free_camera(camera), ft_free_array(infos), NULL);
	camera->origin = ft_point_creator(ft_atod(infos[0]),
			ft_atod(infos[1]), ft_atod(infos[2]));
	camera->normal = ft_vector_creator(ft_atod(infos[3]),
			ft_atod(infos[4]), ft_atod(infos[5]));
	camera->fov = ft_atod(infos[6]);
	ft_free_array(infos);
	if (!camera->origin || !camera->normal)
		return (ft_free_camera(camera), NULL);
	return (camera);
}

t_light	*ft_fill_l_struct(char *line)
{
	t_light	*light;
	char	**infos;

	if (!line)
		return (NULL);
	light = ft_init_lights();
	if (!light)
		return (NULL);
	infos = ft_split(line, "\t\n\v\f\r ,");
	if (!infos || !*infos || ft_array_length(infos) != 7
		|| !ft_check_infos_validity(infos, "L"))
		return (ft_lights_list_clear(&light), ft_free_array(infos), NULL);
	light->origin = ft_point_creator(ft_atod(infos[0]),
			ft_atod(infos[1]), ft_atod(infos[2]));
	light->ratio = ft_atod(infos[3]);
	light->color = ft_color_creator(ft_atod(infos[4]) / 255,
			ft_atod(infos[5]) / 255, ft_atod(infos[6]) / 255);
	ft_free_array(infos);
	if (!light->origin || !light->color)
		return (ft_lights_list_clear(&light), NULL);
	return (light);
}

t_sphere	*ft_fill_sp_struct(char *line)
{
	t_sphere	*sphere;
	char		**infos;

	if (!line)
		return (NULL);
	sphere = ft_init_spheres();
	if (!sphere)
		return (NULL);
	infos = ft_split(line, "\t\n\v\f\r ,");
	if (!infos || !*infos || ft_array_length(infos) != 7
		|| !ft_check_infos_validity(infos, "sp"))
		return (ft_spheres_list_clear(&sphere), ft_free_array(infos), NULL);
	sphere->center = ft_point_creator(ft_atod(infos[0]),
			ft_atod(infos[1]), ft_atod(infos[2]));
	sphere->diameter = ft_atod(infos[3]);
	sphere->color = ft_color_creator(ft_atod(infos[4]) / 255,
			ft_atod(infos[5]) / 255, ft_atod(infos[6]) / 255);
	ft_free_array(infos);
	if (!sphere->center || !sphere->color)
		return (ft_spheres_list_clear(&sphere), NULL);
	return (sphere);
}

t_plane	*ft_fill_pl_struct(char *line)
{
	t_plane		*plane;
	char		**infos;

	if (!line)
		return (NULL);
	plane = ft_init_planes();
	if (!plane)
		return (NULL);
	infos = ft_split(line, "\t\n\v\f\r ,");
	if (!infos || !*infos || ft_array_length(infos) != 9
		|| !ft_check_infos_validity(infos, "pl"))
		return (ft_planes_list_clear(&plane), ft_free_array(infos), NULL);
	plane->point = ft_point_creator(ft_atod(infos[0]),
			ft_atod(infos[1]), ft_atod(infos[2]));
	plane->normal = ft_vector_creator(ft_atod(infos[3]),
			ft_atod(infos[4]), ft_atod(infos[5]));
	plane->color = ft_color_creator(ft_atod(infos[6]) / 255,
			ft_atod(infos[7]) / 255, ft_atod(infos[8]) / 255);
	ft_free_array(infos);
	if (!plane->point || !plane->normal || !plane->color)
		return (ft_planes_list_clear(&plane), NULL);
	return (plane);
}

t_cylinder	*ft_fill_cy_struct(char *line)
{
	t_cylinder	*cylinder;
	char		**infos;

	if (!line)
		return (NULL);
	cylinder = ft_init_cylinders();
	if (!cylinder)
		return (NULL);
	infos = ft_split(line, "\t\n\v\f\r ,");
	if (!infos || !*infos || ft_array_length(infos) != 11
		|| !ft_check_infos_validity(infos, "cy"))
		return (ft_cylinders_list_clear(&cylinder), ft_free_array(infos), NULL);
	cylinder->center = ft_point_creator(ft_atod(infos[0]),
			ft_atod(infos[1]), ft_atod(infos[2]));
	cylinder->axis = ft_vector_creator(ft_atod(infos[3]),
			ft_atod(infos[4]), ft_atod(infos[5]));
	cylinder->diameter = ft_atod(infos[6]);
	cylinder->height = ft_atod(infos[7]);
	cylinder->color = ft_color_creator(ft_atod(infos[8]) / 255,
			ft_atod(infos[9]) / 255, ft_atod(infos[10]) / 255);
	ft_free_array(infos);
	if (!cylinder->center || !cylinder->axis || !cylinder->color)
		return (ft_cylinders_list_clear(&cylinder), NULL);
	return (cylinder);
}
