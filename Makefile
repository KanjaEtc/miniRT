CC = cc

NAME = miniRT
TEST_NAME = miniRT_test

CFLAGS = -Wall -Wextra -Werror
MLX_DIR = include/mlx-linux
MINILIBX = -I/usr/include -I$(MLX_DIR) -O3
MLX_LIBS = -L$(MLX_DIR) -lmlx -lXext -lX11
LDLIBS = $(MLX_LIBS) -lm

CRITERION_CFLAGS ?=
CRITERION_LIBS ?= -lcriterion

LIBFT_DIR = libft
SRCS = srcs/colors_basics.c \
		srcs/colors_operations.c \
	   srcs/canvas_and_colors.c \
	   srcs/canvas_creation.c \
	   srcs/canvas_pixel_to_point.c \
	   srcs/canvas_pixel_to_point2.c \
	   srcs/display.c \
	   srcs/intersection.c \
	   srcs/intersection_cylinder.c \
	   srcs/intersection_sphere.c \
	   srcs/intersection_plane.c \
	   srcs/light_color_at_point.c \
	   srcs/light_objects_normal_cy.c \
	   srcs/light_phong_model.c \
	   srcs/light_reflection.c \
	   srcs/light_sphere_normal.c \
	   srcs/matrix_basics.c \
	   srcs/matrix_operations.c \
	   srcs/matrix_determinant.c \
	   srcs/matrix_inversion.c \
	   srcs/mlx_window.c \
	   srcs/parsing.c \
	   srcs/parsing_check_identifiers.c \
	   srcs/parsing_create_world.c \
	   srcs/parsing_infos_validity.c \
	   srcs/parsing_init_struct.c \
	   srcs/parsing_init_list.c \
	   srcs/parsing_fill_world.c \
	   srcs/ray_sphere_intersection.c \
	   srcs/transformations.c \
	   srcs/tuples_creation.c \
	   srcs/tuples_utils.c \
	   srcs/tuples_comparison.c \
	   srcs/tuples_basic_operations.c \
	   srcs/tuples_complex_operations.c \
	   srcs/utils_free.c \
	   srcs/utils_free_struct.c \
	   srcs/utils_array.c \
	   srcs/utils_list_addback.c \
	   srcs/utils_list_clear.c \
	   srcs/utils_clean_gnl.c \
	   srcs/main.c \

OBJS = $(patsubst srcs/%.c,object/%.o,$(SRCS))


TEST_SRCS = test/test_canvas_and_pixels.c \
			test/test_intersection.c \
			test/test_light_color_at_point.c \
			test/test_light_objects_normal_cy.c \
			test/test_light_phong_model.c \
			test/test_light_reflection.c \
			test/test_light_sphere_normal.c \
			test/test_colors_basics.c \
			test/test_colors_and_canvas.c \
			test/test_matrix_basics.c \
			test/test_matrix_determinant.c \
			test/test_matrix_inversion.c \
			test/test_matrix_operations.c \
			test/test_parsing.c \
			test/test_transformations.c \
			test/test_tuples_creation.c \
			test/test_tuples_comparison.c \
			test/test_tuples_basic_operations.c \
			test/test_tuples_complex_operations.c
			

TEST_OBJS = $(patsubst test/%.c,object/%.o,$(TEST_SRCS))


# Tous les objets du projet sauf main.o et parsing_list.o
PROJECT_TEST_OBJS = $(filter-out object/main.o,$(OBJS))


all: $(NAME)


$(NAME): $(OBJS) $(MLX_DIR)/libmlx.a
	$(MAKE) -C $(LIBFT_DIR)
	$(CC) $(OBJS) -L$(LIBFT_DIR) -lft $(LDLIBS) -o $(NAME)

$(MLX_DIR)/libmlx.a:
	cd $(MLX_DIR) && sh ./configure


object/%.o: srcs/%.c
	@mkdir -p object
	$(CC) $(CFLAGS) $(MINILIBX) -c $< -o $@


test: $(TEST_NAME)
	./$(TEST_NAME)


$(TEST_NAME): $(TEST_OBJS) $(PROJECT_TEST_OBJS) $(MLX_DIR)/libmlx.a
	$(MAKE) -C $(LIBFT_DIR)
	$(CC) $(TEST_OBJS) $(PROJECT_TEST_OBJS) \
		-L$(LIBFT_DIR) -lft \
		$(CRITERION_LIBS) \
		$(LDLIBS) \
		-o $(TEST_NAME)


object/test_%.o: test/test_%.c
	@mkdir -p object
	$(CC) $(CFLAGS) $(MINILIBX) $(CRITERION_CFLAGS) -c $< -o $@
	@echo "Compiled $< into $@"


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
