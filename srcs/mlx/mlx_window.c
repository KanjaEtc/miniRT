#include "../../include/header.h"

int open_window(t_raytracer *raytracer)
{
    raytracer->mlx = mlx_init();
    if (!raytracer->mlx)
    {
        printf("Error: mlx_init failed; check that an X server is available\n");
        return (1);
    }
    raytracer->window = mlx_new_window(raytracer->mlx, 1900, 1000, "miniRT");
    if (!raytracer->window)
    {
        mlx_destroy_display(raytracer->mlx);
        free(raytracer->mlx);
        raytracer->mlx = NULL;
        printf("Error: mlx_new_window failed\n");
        return (1);
    }
    // mlx_hook(raytracer->window, 17, 0, close_window, raytracer);
    return (0);
}

// int key_handling(t_raytracer *raytracer, int keycode)
// {
//     if (keycode == 65307)
//         exit(0);
//     return (0);
// }
