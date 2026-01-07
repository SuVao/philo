# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: pesilva- <pesilva-@student.42lisboa.com    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/01/25 19:22:33 by pesilva-          #+#    #+#              #
#    Updated: 2026/01/06 18:46:02 by pesilva-         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# ==============================================================================
# PROGRAM NAME
# ==============================================================================
NAME        = philo

# ==============================================================================
# COMPILER & FLAGS
# ==============================================================================
CC          = cc
# -pthread is essential for POSIX threads support
# -fsanitize=thread can be used during debugging to detect data races
CFLAGS      = -Wall -Wextra -Werror -g -pthread
# CFLAGS    += -fsanitize=thread

# ==============================================================================
# DIRECTORIES
# ==============================================================================
SRC_DIR     = src
OBJ_DIR     = obj
INC_DIR     = inc

# ==============================================================================
# SOURCE FILES
# ==============================================================================
SRC_FILES   = philo.c \
              math_utils.c \
              cleaning_house.c \
              utils.c \
              init_table.c \
              init_threads.c \
              dinner.c \
              checks.c \
              set_get.c \
              routines.c \
              gamela.c

# ==============================================================================
# PATHS & OBJECTS
# ==============================================================================
# Generates the full path for source files
SRCS        = $(addprefix $(SRC_DIR)/, $(SRC_FILES))
# Generates the object file paths inside OBJ_DIR
OBJS        = $(addprefix $(OBJ_DIR)/, $(SRC_FILES:.c=.o))

# ==============================================================================
# BUILD RULES
# ==============================================================================

# Default rule: Compiles the final executable
all: $(NAME)

# Linking the object files into the final binary
$(NAME): $(OBJS)
	@echo "Linking $(NAME)..."
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)
	@echo "$(NAME) compiled successfully!"

# Compiling source files into object files
# @mkdir -p ensures the obj directory exists before compilation
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -I $(INC_DIR) -c $< -o $@

# ==============================================================================
# CLEANUP RULES
# ==============================================================================

# Removes only the object files and the directory
clean:
	@echo "Cleaning object files..."
	@rm -rf $(OBJ_DIR)

# Removes object files and the executable
fclean: clean
	@echo "Removing $(NAME)..."
	@rm -f $(NAME)

# Force a full re-compilation
re: fclean all

# Declaring rules as .PHONY to prevent conflicts with files of the same name
.PHONY: all clean fclean re