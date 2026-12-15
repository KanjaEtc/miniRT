CC = cc

NAME = miniRT

CFLAGS = -Wall -Wextra -Werror
MLX_DIR = include/mlx-linux
MINILIBX = -I/usr/include -I$(MLX_DIR) -O3
MLX_LIBS = -L$(MLX_DIR) -lmlx -lXext -lX11
LDLIBS = $(MLX_LIBS) -lm

LIBFT_DIR = libft
SRCS = srcs/colors/colors_basics.c \
	   srcs/colors/colors_operations.c \
	   srcrc/colors/colors_convertions.c \
	   srcs/canvas/canvas_and_colors.c \
	   srcs/canvas/canvas_creation.c \
	   srcs/canvas/canvas_pixel_to_point.c \
	   srcs/canvas/canvas_pixel_to_point2.c \
	   srcs/display.c \
	   srcs/intersections/intersection.c \
	   srcs/intersections/intersection_cylinder.c \
	   srcs/intersections/intersection_sphere.c \
	   srcs/intersections/intersection_plane.c \
	   srcs/light/light_color_at_point.c \
	   srcs/light/light_objects_normal_cy.c \
	   srcs/light/light_phong_model.c \
	   srcs/light/light_reflection.c \
	   srcs/light/light_sphere_normal.c \
	   srcs/matrix/matrix_basics.c \
	   srcs/matrix/matrix_operations.c \
	   srcs/matrix/matrix_determinant.c \
	   srcs/matrix/matrix_inversion.c \
	   srcs/mlx/mlx_window.c \
	   srcs/mlx/mlx_image.c \
	   srcs/parsing/parsing.c \
	   srcs/parsing/parsing_check_identifiers.c \
	   srcs/parsing/parsing_create_world.c \
	   srcs/parsing/parsing_infos_validity.c \
	   srcs/parsing/parsing_init_struct.c \
	   srcs/parsing/parsing_init_list.c \
	   srcs/parsing/parsing_fill_world.c \
	   srcs/ray_sphere_intersection.c \
	   srcs/transformations.c \
	   srcs/tuples/tuples_creation.c \
	   srcs/tuples/tuples_utils.c \
	   srcs/tuples/tuples_comparison.c \
	   srcs/tuples/tuples_basic_operations.c \
	   srcs/tuples/tuples_complex_operations.c \
	   srcs/utils/utils_free.c \
	   srcs/utils/utils_free_struct.c \
	   srcs/utils/utils_array.c \
	   srcs/utils/utils_list_addback.c \
	   srcs/utils/utils_list_clear.c \
	   srcs/utils/utils_clean_gnl.c \
	   srcs/main.c \

OBJS = $(SRCS:.c=.o)

all: $(NAME)


$(NAME): $(OBJS) $(MLX_DIR)/libmlx.a
	$(MAKE) -C $(LIBFT_DIR)
	$(CC) $(OBJS) -L$(LIBFT_DIR) -lft $(LDLIBS) -o $(NAME)

$(MLX_DIR)/libmlx.a:
	cd $(MLX_DIR) && sh ./configure


object/%.o: srcs/%.c
	@mkdir -p object
	$(CC) $(CFLAGS) $(MINILIBX) -c $< -o $@


clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	@echo "Libft has been cleaned"
	rm -f $(OBJS) $(TEST_OBJS) *.o srcs/*.o test/*.o
	@echo "Objects have been cleaned"


fclean: clean
	$(MAKE) -C $(LIBFT_DIR) fclean
	@echo "Libft has been cleaned"
	rm -f $(NAME) $(TEST_NAME)
	@echo "Project has been cleaned"


re: fclean all


.PHONY: all test clean fclean re
