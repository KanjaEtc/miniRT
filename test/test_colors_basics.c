#include "../include/header.h"
# include <criterion/criterion.h>

Test(canvas, color_creator)
{
	t_tuple *color = ft_color_creator(0, 01, +0.5);
	
	cr_assert_eq(color->x, 0);
	cr_assert_eq(color->y, 1);
	cr_assert_eq(color->z, 0.5);
	cr_assert_eq(color->w, -1);
}

Test(canvas, is_a_color)
{
	t_tuple *color = ft_color_creator(0, 01, +0.5);
	t_tuple *not_color = ft_vector_creator(1, 0, 0);

	cr_assert(ft_is_a_color(color));
	cr_assert(!ft_is_a_color(not_color));
}

Test(canvas, colors_equality)
{
	t_tuple *color1 = ft_color_creator(0, 01, +0.5);
	t_tuple *color2 = ft_color_creator(0, 01, +0.5);
	t_tuple *color3 = ft_color_creator(0, 01, +0.5001);
	t_tuple *not_color = ft_vector_creator(1, 0, 0);

	cr_assert(ft_colors_equality(color1, color2));
	cr_assert(!ft_colors_equality(color1, color3));
	cr_assert(!ft_colors_equality(color1, not_color));
}