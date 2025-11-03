# --- Executable name ---
NAME := tests

# --- Directories ---
ENVCTL_DIR := ../envctl
BUILTINS_DIR := ../builtins
LIBFT_DIR := ../libft

# --- Compiler and flags ---
CC := cc
CFLAGS := -g3
CPPFLAGS := -I ../ -I $(LIBFT_DIR) -I $(ENVCTL_DIR) -I $(BUILTINS_DIR)

# --- Sources ---
SRC_L := ../tokens.c ../lexer_handle_states.c ../ast.c ../do_pipe.c ../exec_cmd.c ../print_tree.c \
	../redirections.c ../tree_interpreter.c tests_tokens.c ../assignments.c ../expansion.c
SRC_ENV := $(wildcard $(ENVCTL_DIR)/*.c)
SRC_BUILTINS := $(wildcard $(BUILTINS_DIR)/*.c)

SRC := $(SRC_L) $(SRC_ENV) $(SRC_BUILTINS)
OBJ := $(SRC:.c=.o)

HEADERS := ../ast.h ../tokens.h ../minishell.h \
	$(ENVCTL_DIR)/envctl.h $(BUILTINS_DIR)/builtins.h

LIBFT := $(LIBFT_DIR)/libft.a

# --- Build rules ---
all: $(NAME)

$(NAME): $(LIBFT) $(OBJ)
	$(CC) $(CFLAGS) $(CPPFLAGS) $(OBJ) $(LIBFT) -o $(NAME)
	@echo "✅ Build complete: $(NAME)"

$(LIBFT):
	@$(MAKE) -C $(LIBFT_DIR)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	@rm -f $(OBJ)
	@$(MAKE) -C $(LIBFT_DIR) clean
	@echo "🧹 Cleaned object files"

fclean: clean
	@rm -f $(NAME)
	@$(MAKE) -C $(LIBFT_DIR) fclean
	@echo "🧼 Removed executable"

re: fclean all

.PHONY: all clean fclean re
