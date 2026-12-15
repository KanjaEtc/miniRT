/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   header.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adbarth <adbarth@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/08 11:50:00 by adbarth           #+#    #+#             */
/*   Updated: 2026/09/08 11:50:03 by adbarth          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HEADER_H
# define HEADER_H

# include "../libft/libft.h"
# include "mlx-linux/mlx.h"
# include <stdlib.h>
# include <math.h>
# include <stdio.h>
# include <float.h>
# include <unistd.h>
# include <fcntl.h>
# include <stdbool.h>

typedef struct s_tuple
{
	double	x;
	double	y;
	double	z;
	double	w;
}	t_tuple;

typedef struct s_light
{
	t_tuple			*origin;
	t_tuple			*color;
	double			ratio;
	struct s_light	*next;
}	t_light;

typedef struct s_camera
{
	t_tuple		*origin;
	t_tuple		*normal;
	double		fov;
}	t_camera;

typedef struct s_ambient
{
	double		ratio;
	t_tuple		*color;
}	t_ambient;

typedef struct s_canvas
{
	int		width;
	int		height;
	t_tuple	**pixel_grid;
}	t_canvas;


typedef struct s_object
{
	t_tuple	*coordinates;
	t_tuple	*color;
	t_tuple	*normal;

	char	*identifier;

	double	radius;
	t_tuple	*axis;
	bool	upper_cap;
	bool	bottom_cap;
}	t_object;

typedef struct s_intersection
{
	double		*t_value;
	t_object	*object;
	t_tuple		*coordinates;
	t_tuple		*color;

	double		distance_to_camera;
}	t_intersection;

typedef struct s_intersection_list
{
	t_intersection				*intersection;
	struct s_intersection_list	*next;
}	t_intersection_list;

typedef struct s_sphere
{
	t_tuple			*center;
	t_tuple			*color;
	double			diameter;
	t_intersection_list	**t_list;
	struct s_sphere	*next;
}	t_sphere;

typedef struct s_plane
{
	t_tuple			*point;
	t_tuple			*normal;
	t_tuple			*color;
	struct s_plane	*next;
}	t_plane;

typedef struct s_cylinder
{
	t_tuple				*center;
	t_tuple				*axis;
	t_tuple				*color;
	double				diameter;
	double				height;
	struct s_cylinder	*next;
}	t_cylinder;


typedef struct s_matrix
{
	double	**mtx;
	int		n;
}	t_matrix;

typedef struct s_ray
{
	t_tuple	*origin;
	t_tuple	*direction;
}	t_ray;

typedef struct s_world
{
	t_canvas	*canvas;

	t_ambient	*ambient;
	t_camera	*camera;

	t_light		*lights;

	t_sphere	*spheres;
	t_cylinder	*cylinders;
	t_plane		*planes;

}	t_world;


typedef struct s_raytracer
{
	void	*mlx;
	void	*window;
	t_world	*world;
	void	*image;
}	t_raytracer;

/* =============================== PARSER ============================== */

/* parsing.c */
t_world			*ft_parser(char *file_name);
int				ft_check_rt_extension(char *file_name);

/* parsing_create_world.c */
t_world			*ft_create_world(int fd);

/* parsing_fill_world.c */
t_camera		*ft_fill_c_struct(char *line);
t_light			*ft_fill_l_struct(char *line);
t_sphere		*ft_fill_sp_struct(char *line);
t_plane			*ft_fill_pl_struct(char *line);
t_cylinder		*ft_fill_cy_struct(char *line);

/* parsing_infos_validity.c */
int				ft_check_infos_validity(char **infos, char *identifier);

/* parsing_check_identifiers.c */
// int			ft_check_identifiers_validity(t_map *map);
int				ft_check_mandatory_identifiers(t_world *world);

/* parsing_check_parameters.c */
// int			ft_check_parameters(t_map *map);

/* parsing_init_struct */
t_world			*ft_init_world(void);
t_ambient		*ft_init_ambient(void);
t_camera		*ft_init_camera(void);

/* parsing_init_list */
t_light			*ft_init_lights(void);
t_sphere		*ft_init_spheres(void);
t_plane			*ft_init_planes(void);
t_cylinder		*ft_init_cylinders(void);

/* =============================== CANVAS ============================== */

/* canvas_and_colors.c */
t_tuple			*ft_get_pixel_color(t_canvas *canvas, int w, int h);
void			ft_write_pixel_color(t_canvas *canvas, int w, int h,
					t_tuple *color);

/* canvas_creation.c */
t_canvas		*ft_canvas_creator(int width, int height);
t_tuple			**ft_pixel_grid_allocator(int width, int height);

/* canvas_pixel_to_point.c */
t_tuple			*ft_from_pixel_to_point(t_world *world, t_canvas *canvas,
					t_tuple *pixel);

/* canvas_pixel_to_point2.c */
t_tuple			*ft_compute_point_first_part(t_tuple *right, t_tuple *up,
					double x, double y);
t_tuple			*ft_compute_point_second_part(t_world *world,
					t_tuple *first_part);

/* =============================== COLORS ============================== */

/* colors_basics.c */
bool			ft_colors_equality(t_tuple *c1, t_tuple *c2);
bool			ft_is_a_color(t_tuple *color);
t_tuple			*ft_color_creator(double x, double y, double z);

/* colors_operations.c */
t_tuple			*ft_colors_multiplication(t_tuple *c1, t_tuple *c2);
t_tuple			*ft_color_by_ratio_multiplication(t_tuple *color, double ratio);
t_tuple			*ft_colors_addition(t_tuple *c1, t_tuple *c2);
t_tuple			*ft_colors_subtraction(t_tuple *c1, t_tuple *c2);

/* colors_convertions.c */
int				rgb_to_int(t_tuple *color);

/* =============================== DISPLAY ETC ============================== */

/* display.c */
void			ft_display_matrix(t_matrix *matrix);
void			ft_display_world(t_world *world);
void			ft_display_tuple(t_tuple *t);
void			test_fill_matrix(t_matrix *matrix, double start);

/* =============================== INTERSECTION ============================= */

/* intersection.c */
t_intersection	*ft_intersection(t_world *world, t_ray *ray);
t_intersection	*ft_closest_intersection(t_intersection *i1, t_intersection *i2,
					t_intersection *i3);
t_intersection	*ft_add_dist(t_world *world,
					t_intersection *intersection, double distance);

/* intersection_plane.c */
t_intersection	*ft_ray_planes_intersection(t_world *world, t_ray *ray);
t_intersection	*ft_check_plane_intersection(t_world *world, t_ray *ray,
					t_plane *plane);
t_tuple			*ft_find_point_coordinates(t_ray *ray, double distance);

/* intersection_cylinder.c */
t_intersection	*ft_ray_cylinders_intersection(t_world *world, t_ray *ray);

/* intersection_sphere.c */
t_intersection	*ft_ray_spheres_intersection(t_world *world, t_ray *ray);

t_intersection *sphere_intersection(t_world *world, t_ray *ray);

/* =============================== LIGHT ============================== */

/* light_color_at_point.c */
t_tuple			*ft_color_at_a_point(t_world *world,
					t_intersection *intersection);

/* light_objects_normal_cy.c */
t_tuple			*ft_object_intersection_normal(t_intersection *intersection);

/* light_normal_sphere.c */
t_tuple			*ft_normal_at_sphere_point(t_sphere *sphere,
					t_matrix *transform, t_tuple *world_point);
t_tuple			*ft_sphere_intersection_normal(t_intersection *intersection);

/* light_phong_model.c */
t_tuple			*ft_compute_amb(t_world *world, t_object *object);
t_tuple			*ft_compute_diff(t_world *world, t_intersection *intersection);
t_tuple			*ft_compute_spec(t_world *world, t_intersection *intersection);

/* light_reflection.c */
t_tuple			*ft_reflect(t_tuple *v_in, t_tuple *v_normal);

/* =============================== MATRICES ============================== */

/* matrix_creation.c */
t_matrix		*ft_matrix_creator(int n);
int				ft_matrix_equality(t_matrix *a, t_matrix *b);
t_matrix		*ft_identity_matrix_creator(int n);
t_matrix		*ft_identity_matrix_creator(int n);

/* matrix_operations.c */
t_matrix		*ft_matrices_multplication(t_matrix *a, t_matrix *b);
t_tuple			*ft_matrix_by_tuple_multiplication(t_matrix *m, t_tuple *t);
t_matrix		*ft_transpose_matrix(t_matrix *m);

/* matrix_determinant.c */
t_matrix		*ft_submatrix(t_matrix *m, int row, int col);
double			ft_minor(t_matrix *m, int row, int col);
double			ft_cofactor(t_matrix *m, int row, int col);
double			ft_matrix_determinant(t_matrix *m);

/* matrix_inversion.c */
int				ft_is_matrix_invertible(t_matrix *m);
t_matrix		*ft_inverse(t_matrix *m);

/* ============================ RAYS =========================== */

/* ray_sphere_intersection.c */
t_ray			*ft_create_ray(t_tuple *origin, t_tuple *direction);
t_tuple			*ft_ray_point_distance(t_ray *ray, double t);
int				discriminant(t_sphere *sphere, t_ray *ray);
t_sphere		*create_sphere (t_tuple *center, double radius);
t_intersection_list	*ray_sphere_intersect(t_sphere *sphere, t_ray *ray);

/* ============================ TRANSFORMATIONS =========================== */

/* transformations.c */
t_matrix		*ft_translation(double x, double y, double z);
t_matrix		*ft_scaling(double x, double y, double z);
t_matrix		*ft_x_axis_rotation(double radians);
t_matrix		*ft_y_axis_rotation(double radians);
t_matrix		*ft_z_axis_rotation(double radians);

/* =============================== TUPLES ============================== */

/* tuples_creation.c */
int				ft_is_a_vector(t_tuple *tuple);
int				ft_is_a_point(t_tuple *tuple);
t_tuple			*ft_vector_creator(double x, double y, double z);
t_tuple			*ft_point_creator(double x, double y, double z);

/* tuples_comparison.c */
int				ft_vectors_equality(t_tuple *v1, t_tuple *v2);
int				ft_points_equality(t_tuple *p1, t_tuple *p2);
double			ft_abs(double n);

/* tuples_basic_operations.c */
t_tuple			*ft_tuples_addition(t_tuple *t1, t_tuple *t2);
t_tuple			*ft_tuples_subtraction(t_tuple *t1, t_tuple *t2);
t_tuple			*ft_tuple_opposite(t_tuple *t);
t_tuple			*ft_vector_by_scalar_multiplication(t_tuple *vector,
					double scalar);
t_tuple			*ft_vector_by_scalar_division(t_tuple *vector, double scalar);

/* tuples_complex_operations */
double			ft_vector_length(t_tuple *v);
t_tuple			*ft_normalize(t_tuple *vector);
t_tuple			*ft_points_subtraction_normal(t_tuple *p1, t_tuple *p2);
double			ft_dot_product(t_tuple *v1, t_tuple *v2);
t_tuple			*ft_cross_product(t_tuple *v1, t_tuple *v2);

/* tuples_utils.c */
int				ft_is_a_normalized_vector(t_tuple *vector);

/* =============================== UTILS ============================== */

/* utils_list_addback.c */
void			ft_l_addback(t_light **lights, t_light *new);
void			ft_sp_addback(t_sphere **spheres, t_sphere *new);
void			ft_pl_addback(t_plane **planes, t_plane *new);
void			ft_cy_addback(t_cylinder **cylinders, t_cylinder *new);

/* utils_list_clear.c */
void			ft_lights_list_clear(t_light **lights);
void			ft_spheres_list_clear(t_sphere **spheres);
void			ft_planes_list_clear(t_plane **planes);
void			ft_cylinders_list_clear(t_cylinder **cylinders);

/* utils_free.c */
void			*ft_free_double_array(double **array, int index);
void			*ft_free_intersection(t_intersection *intersection);
void			*ft_free_matrix(t_matrix *m);
void			*ft_free_tuple_array(t_tuple **array, int index);

/* utils_free_struct.c */
void			*ft_free_world(t_world *world);
void			ft_free_ambient(t_ambient *ambient);
void			ft_free_camera(t_camera *camera);

/* utils_array.c */
int				ft_array_length(char **array);

/* utils_clean_gnl.c */
void			ft_clean_gnl(int fd);

/*==========MLX==========*/

/* mlx_window.c */
int				open_window(t_raytracer *raytracer);
int				close_window(t_raytracer *raytracer);

/* mlx_image.c */

#endif
