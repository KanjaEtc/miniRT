#include "../../include/header.h"
# include <criterion/criterion.h>

Test(colors, rgb_to_int)
{
    t_tuple *color = ft_color_creator(0.5, 0.25, 0.75);
    int result = rgb_to_int(color);

    cr_assert_eq(result, 0x7F3FBF);
}