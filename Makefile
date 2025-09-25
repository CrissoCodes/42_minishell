# Just enough of the makefile so it makes it so
# I don't get false inclusion problems

NAME :=	minishell

LIBFT_DIR := ./libft
LIBFT := $(LIBFT_DIR)/libft.a

CC = cc
CWARN = -Wall -Wextra -Werror
CINCLUDES = -I. -I$(LIBFT_DIR)
CFLAGS = $(CWARN) $(CINCLUDES)
CLIBS = -L$(LIBFT_DIR) -lft -lreadline
