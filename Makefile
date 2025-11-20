NAME :=	minishell

# --- Directories ---

ENVCTL_DIR := envctl
BUILTINS_DIR := builtins
EXECUTION_DIR := execution
PARSING_DIR := parsing
LIBFT_DIR := libft

LIBFT := $(LIBFT_DIR)/libft.a

DEPS :=	$(LIBFT_DIR)/libft.h \
		./builtins/builtins.h \
		$(wildcard ./envctl/*.h) \
		$(wildcard ./execution/*.h) \
		$(wildcard ./execution/*/*.h) \
		$(wildcard signaling/*.h) \
		$(wildcard ./parsing/*.h) \
		$(wildcard ./parsing/*/*.h)

SRCS :=	main.c \
		$(wildcard builtins/*.c) \
		$(wildcard envctl/*.c) \
		$(wildcard envctl/utils/*.c) \
		$(wildcard parsing/*.c) \
		$(wildcard parsing/*/*.c) \
		$(wildcard execution/*.c) \
		$(wildcard execution/utils/*.c) \
		$(wildcard signaling/*.c)
# REMOVE the wildcards

OBJS_DIR :=	./objs
OBJS :=		$(SRCS:%.c=$(OBJS_DIR)/%.o)

CC = cc
CWARN = -Wall -Wextra -Werror
CINCLUDES =	-I. \
			-I$(LIBFT_DIR) \
			-I $(PARSING_DIR)/parser \
			-I $(PARSING_DIR)/lexer \
			-I $(PARSING_DIR)/expansion \
			-I $(ENVCTL_DIR) \
			-I $(ENVCTL_DIR) \
			-I $(BUILTINS_DIR) \
			-I $(EXECUTION_DIR) \
			-I ./signaling
CFLAGS = $(CWARN) $(CINCLUDES) -g -fsanitize=address
CLIBS = -L$(LIBFT_DIR) -lft -lreadline

all: $(NAME)

bonus: all

$(NAME): $(OBJS) $(DEPS) $(LIBFT)
	@echo Compiling: $@
	@$(CC) $(CFLAGS) $(OBJS) $(CLIBS) -o $(NAME)

$(OBJS): $(OBJS_DIR)/%.o: %.c $(DEPS) | $(OBJS_DIR)
	@echo Compiling: $@
	@$(CC) $(CFLAGS) -c $< -o $@

$(LIBFT):
	@ echo MAKE: libft
	@$(MAKE) -C $(LIBFT_DIR)

$(OBJS_DIR):
	@echo Creating objs dirs
	@mkdir -p $(OBJS_DIR)
	@mkdir -p $(OBJS_DIR)/builtins/
	@mkdir -p $(OBJS_DIR)/envctl/
	@mkdir -p $(OBJS_DIR)/envctl/utils/
	@mkdir -p $(OBJS_DIR)/parsing/
	@mkdir -p $(OBJS_DIR)/parsing/expansion
	@mkdir -p $(OBJS_DIR)/parsing/lexer
	@mkdir -p $(OBJS_DIR)/parsing/parser
	@mkdir -p $(OBJS_DIR)/execution/
	@mkdir -p $(OBJS_DIR)/execution/utils/
	@mkdir -p $(OBJS_DIR)/signaling

clean:
	@ echo CLEAN
	@rm -f $(OBJS)
	@rm -df $(OBJS_DIR)/builtins/
	@rm -df $(OBJS_DIR)/envctl/utils/
	@rm -df $(OBJS_DIR)/envctl/
	@rm -df $(OBJS_DIR)/parsing/expansion
	@rm -df $(OBJS_DIR)/parsing/lexer
	@rm -df $(OBJS_DIR)/parsing/parser
	@rm -df $(OBJS_DIR)/parsing/
	@rm -df $(OBJS_DIR)/execution/utils/
	@rm -df $(OBJS_DIR)/execution/
	@rm -df $(OBJS_DIR)/signaling
	@rm -df $(OBJS_DIR)

fclean: clean
	@ echo FCLEAN
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re bonus
