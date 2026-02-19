NAME = fractol

CC = cc
CFLAGS = -Wextra -Werror -Wall -g -Imlx
COMPILE = $(CC) $(CFLAGS) -c 
ARCHIVE = ar rc $(NAME)

MINILIBX = ./minilibx-linux
MLX_A = -L$(MINILIBX) -lmlx
MLXFLAGS = -lX11 -lXext -lm

GREEN=\033[0;32m
RED=\033[0;31m
RESET=\033[0m

SRC = main.c colors.c core.c engine.c engine_fractals.c events.c rendering.c \
	utils.c viewport.c colors_utils.c core_initers.c parser_1.c \
	rendering_buffer.c parser_2.c events_register.c

		

all: $(NAME)

$(NAME):  $(SRC)
	@make all -C $(MINILIBX)
	@$(CC) $(CFLAGS) -I. $(SRC) $(MLX_A) $(MLXFLAGS) -o $(NAME)
	@echo "$(GREEN)	FRACTOL COMPILED!$(RESET)"


RM = rm -f

clean:
	@$(RM)
	@make clean -C $(MINILIBX)

fclean: clean
	@make clean -C $(MINILIBX)
	@$(RM) $(NAME)
	@echo "$(RED)	FRACTOL DESTROYED! $(RESET)"

re: fclean all