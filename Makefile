NAME :=	minishell

LIBFT_DIR := ./libft
LIBFT := $(LIBFT_DIR)/libft.a

DEPS :=	$(LIBFT_DIR)/libft.h \
		./builtins/builtins.h \
		./envctl/envctl.h \
		./execution/execution.h \
		./parsing/ast.h \
		./parsing/tokens.h \
		./parsing/expansion.h

SRCS :=	main.c \
		$(wildcard ./builtins/*.c) \
		$(wildcard ./envctl/*.c) \
		$(wildcard ./parsing/*.c) \
		$(wildcard ./execution/*.c) \
		$(wildcard ./execution/utils/*.c)
# REMOVE the wildcards

OBJS_DIR :=	./objs
OBJS :=		$(SRCS:%.c=$(OBJS_DIR)/%.o)

CC = cc
CWARN = #-Wall -Wextra -Werror
CINCLUDES = -I. -I$(LIBFT_DIR)
CFLAGS = $(CWARN) $(CINCLUDES)
CLIBS = -L$(LIBFT_DIR) -lft -lreadline

all: $(NAME)

bonus: all

$(NAME): $(OBJS) $(DEPS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(CLIBS) -o $(NAME)

$(OBJS): $(OBJS_DIR)/%.o: %.c $(DEPS) | $(OBJS_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(OBJS_DIR):
	mkdir -p $(OBJS_DIR)
	mkdir -p $(OBJS_DIR)/builtins/
	mkdir -p $(OBJS_DIR)/envctl/
	mkdir -p $(OBJS_DIR)/parsing/
	mkdir -p $(OBJS_DIR)/execution/
	mkdir -p $(OBJS_DIR)/execution/utils/

clean:
	rm -f $(OBJS)
	rm -df $(OBJS_DIR)/builtins/
	rm -df $(OBJS_DIR)/envctl/
	rm -df $(OBJS_DIR)/parsing/
	rm -df $(OBJS_DIR)/execution/utils/
	rm -df $(OBJS_DIR)/execution/
	rm -df $(OBJS_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re bonus
