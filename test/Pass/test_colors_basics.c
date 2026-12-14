#include "../../include/header.h"
# include <criterion/criterion.h>

Test(colors, color_creator)
{
	t_tuple *color = ft_color_creator(0, 01, +0.5);
	
	cr_assert_eq(color->x, 0);
	cr_assert_eq(color->y, 1);
	cr_assert_eq(color->z, 0.5);
	cr_assert_eq(color->w, -1);
}

Test(colors, is_a_color)
{
	t_tuple *color = ft_color_creator(0, 01, +0.5);
	t_tuple *not_color = ft_vector_creator(1, 0, 0);

	cr_assert(ft_is_a_color(color));
	cr_assert(!ft_is_a_color(not_color));
}

Test(colors, colors_equality)
{
	t_tuple *color1 = ft_color_creator(0, 01, +0.5);
	t_tuple *color2 = ft_color_creator(0, 01, +0.5);
	t_tuple *color3 = ft_color_creator(0, 01, +0.5001);
	t_tuple *not_color = ft_vector_creator(1, 0, 0);

	cr_assert(ft_colors_equality(color1, color2));
	cr_assert(!ft_colors_equality(color1, color3));
	cr_assert(!ft_colors_equality(color1, not_color));
}

Test(colors, colors_addition)
{
	t_tuple *color1 = ft_color_creator(0.2, 0.3, 0.4);
	t_tuple *color2 = ft_color_creator(0.4, 0.5, 0.6);
	t_tuple *result = ft_colors_addition(color1, color2);

	cr_assert(ft_colors_equality(result, ft_color_creator(0.6, 0.8, 1.0)));
}

Test(colors, colors_subtraction)
{
	t_tuple *color1 = ft_color_creator(0.5, 0.7, 0.9);
	t_tuple *color2 = ft_color_creator(0.2, 0.3, 0.4);
	t_tuple *result = ft_colors_subtraction(color1, color2);

	cr_assert(ft_colors_equality(result, ft_color_creator(0.3, 0.4, 0.5)));
}

Test(colors, colors_multiplication)
{
	t_tuple *color1 = ft_color_creator(1.0, 0.2, 0.4);
	t_tuple *color2 = ft_color_creator(0.9, 1.0, 0.1);
	t_tuple *color3 = ft_color_creator(0.9, 0.2, 0.04);

	t_tuple *result = ft_colors_multiplication(color1, color2);
	t_tuple *result2 = ft_colors_multiplication(color2, color3);

	cr_assert(ft_colors_equality(result, ft_color_creator(0.9, 0.2, 0.04)));
	cr_assert(ft_colors_equality(result2, ft_color_creator(0.81, 0.2, 0.004)));
}

Test(colors, color_by_ratio_multiplication)
{
	t_tuple *color = ft_color_creator(0.2, 0.3, 0.4);
	double ratio = 2.0;
	double ratio2 = 0.5;
	t_tuple *result = ft_color_by_ratio_multiplication(color, ratio);
	t_tuple *result2 = ft_color_by_ratio_multiplication(color, ratio2);

	cr_assert(ft_colors_equality(result, ft_color_creator(0.4, 0.6, 0.8)));
	cr_assert(ft_colors_equality(result2, ft_color_creator(0.1, 0.15, 0.2)));
}