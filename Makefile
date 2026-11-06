#CC = cc
#CFLAGS = -Wall -Wextra -Werror
#INC = includes/utils.h
#
#SRCS = srcs/main.c srcs/utils.c srcs/utils2.c srcs/utils3.c
#
#OBJS = $(SRCS:.c=.o)
#
#NAME = printf.a
#
#all: $(NAME)
#
#$(NAME): $(OBJS)
#	ar rcs $(NAME) $(OBJS)
#
#
#
#%.o: %.c $(INC)
#	$(CC) $(CFLAGS) -I. -c $< -o $@
#
#clean:
#	rm -f $(OBJS)
#
#fclean: clean`
#	rm -f $(NAME)
#
#re: fclean all
#
#.PHONY:clean
all :
	@cc -Wall -Wextra -Werror srcs/*
	@./a.out
	@rm -rf a.out