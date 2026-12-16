#ifndef STRUCTS_H
# define STRUCTS_H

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

#endif