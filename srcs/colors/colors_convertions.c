#include "../../include/header.h"

int rgb_to_int(t_tuple *color)
{
    int color_int;

    color_int = 0;

    color_int |= (int)(color->x * 255) << 16;
    color_int |= (int)(color->y * 255) << 8;
    color_int |= (int)(color->z * 255);

    return (color_int);
}

// void hex_to_mlx()