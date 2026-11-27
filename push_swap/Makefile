NAME = push_swap
CC = cc
CFLAGS = -Wall -Wextra -Werror
CPPFLAGS = -Iinclude
OBJECTS = src/main.o src/stack.o src/options.o src/swap.o src/push.o
OBJECTS += src/rotate.o src/reverse_rotate.o src/disorder.o
OBJECTS += src/simple.o src/rank.o src/medium.o src/complex.o
OBJECTS += src/moves.o src/bench.o src/small.o src/simple_cost.o
PRACTICE = practice/stack_practice

.PHONY: all run clean fclean re

all: $(NAME)

$(NAME): $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $@

$(OBJECTS): include/push_swap.h

$(PRACTICE): practice/stack_practice.c
	$(CC) $(CFLAGS) $< -o $@

run: $(PRACTICE)
	./$(PRACTICE)

clean:
	$(RM) $(OBJECTS) $(PRACTICE)

fclean: clean
	$(RM) $(NAME)

re: fclean
	$(MAKE) all
