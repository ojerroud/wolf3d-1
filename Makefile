# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: yokartou <yokartou@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2018/03/12 21:43:25 by yokartou          #+#    #+#              #
#    Updated: 2018/03/14 13:28:35 by yokartou         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = Wolf3d

CC = cc

CFLAGS = -Wall -Werror -Wextra -std=gnu17

UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S),Linux)
	MLX_DIR = minilibx-linux
	MLXFLAGS = -L$(MLX_DIR) -lmlx -lXext -lX11 -lm -lz
else
	MLX_DIR = minilibx
	MLXFLAGS = -L$(MLX_DIR) -lmlx -framework OpenGL -framework AppKit
endif

SRC_DIR = srcs

INC_DIR = incs

OBJ_DIR = objs

LIBS = -L./libft/ -lft

SRC = draw.c \
	  error.c \
	  init.c \
	  key.c \
	  main.c \
	  move.c \
	  ray.c \
	  read.c \
	  texture.c

OBJ = $(SRC:%.c=objs/%.o)

all : objs $(NAME)

objs :
	@mkdir objs

$(NAME): $(OBJ)
	@make -C libft/
	@make -C $(MLX_DIR)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJ) $(LIBS) $(MLXFLAGS) #-g -fsanitize=address
	@echo "Wolf3d Done"

objs/%.o: $(SRC_DIR)/%.c $(INC_DIR)/wolf.h
	@$(CC) $(CFLAGS) -I $(MLX_DIR) -I $(INC_DIR) -o $@ -c $<

clean:
	@make -C libft/ clean
	@make -C $(MLX_DIR) clean
	@rm -rf objs

fclean: clean
	@rm -f $(NAME)
	@make -C libft/ fclean

re: fclean all

.PHONY: all clean fclean re
