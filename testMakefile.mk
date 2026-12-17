CC = cc

TEST_NAME = miniRT_test

CFLAGS = -Wall -Wextra -Werror
MLX_DIR = include/mlx-linux
MINILIBX = -I/usr/include -I$(MLX_DIR) -O3

MLX_LIBS = -L$(MLX_DIR) -lmlx -lXext -lX11
LDLIBS = $(MLX_LIBS) -lm

#For Mady's laptop
#CRITERION_CFLAGS ?=
#CRITERION_LIBS ?= -lcriterion

#For 42 monitors
CRITERION_INC = -I /home/marotsen/Criterion/include
CRITERION_LIBS = -L /home/marotsen/Criterion/build/src -lcriterion

LIBFT_DIR = libft

SRCS = srcs/colors/colors_basics.c \
	   srcs/colors/colors_operations.c \
	   srcs/colors/colors_convertions.c \
	   srcs/canvas/canvas_and_colors.c \
	   srcs/canvas/canvas_creation.c \
	   srcs/canvas/canvas_pixel_to_point.c \
	   srcs/canvas/canvas_pixel_to_point2.c \
	   srcs/debug.c \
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

TEST_SRCS = test/test_ray_sphere.c
#test/Pass/test_tuples_creation.c \
			test/Pass/test_tuples_comparison.c \
 			test/Pass/test_tuples_basic_operations.c \
 			test/Pass/test_tuples_complex_operations.c \
			test/Pass/test_colors_and_canvas.c \
			test/Pass/test_colors_convertions.c \
			test/Pass/test_canvas_and_pixels.c \
			test/Pass/test_colors_basics.c \
			test/Pass/test_parsing.c 
# 			test/test_intersection.c \
# 			test/test_light_color_at_point.c \
# 			test/test_light_objects_normal_cy.c \
# 			test/test_light_phong_model.c \
# 			test/test_light_reflection.c \
# 			test/test_light_sphere_normal.c \
# 			test/test_matrix_basics.c \
# 			test/test_matrix_determinant.c \
# 			test/test_matrix_inversion.c \
# 			test/test_matrix_operations.c 
			
# 			test/test_transformations.c \
# 			
# 			 #
			
TEST_OBJS = $(TEST_SRCS:.c=.o)
PROJECT_TEST_OBJS = $(filter-out srcs/main.o,$(SRCS:.c=.o))

srcs/%.o: srcs/%.c
	$(CC) $(CFLAGS) $(MINILIBX) -c $< -o $@

test/%.o: test/%.c
	$(CC) $(CFLAGS) $(MINILIBX) $(CRITERION_INC) -c $< -o $@

#For Mady's laptop
#$(MLX_DIR)/libmlx.a:
#	cd $(MLX_DIR) && sh ./configure

#For 42 monitors
$(MLX_DIR)/libmlx.a:
	cd $(MLX_DIR) && MAKEFLAGS='CFLAGS=-O3\ -I/usr/include\ -std=gnu17\ -I..\ -g' sh ./configure
test: $(TEST_NAME)
	./$(TEST_NAME)


$(TEST_NAME): $(TEST_OBJS) $(PROJECT_TEST_OBJS) $(MLX_DIR)/libmlx.a
	$(MAKE) -C $(LIBFT_DIR)
	$(CC) $(TEST_OBJS) $(PROJECT_TEST_OBJS) \
		-L$(LIBFT_DIR) -lft \
		$(CRITERION_LIBS) \
		$(LDLIBS) \
		-o $(TEST_NAME)

.PHONY: test
