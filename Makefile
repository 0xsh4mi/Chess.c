CC       = gcc
CFLAGS   = -std=c17 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wvla \
           -Wstrict-prototypes -Wmissing-prototypes -Wcast-qual \
           -g3 -Og -fsanitize=address,undefined -Iincludes
LDFLAGS  = -fsanitize=address,undefined
DEPFLAGS = -MMD -MP

SRC      = $(wildcard src/*.c)
OBJ      = $(SRC:.c=.o)
NAME     = libmy.a

TEST_SRC = $(wildcard tests/test_*.c)
TEST_BIN = $(TEST_SRC:.c=)

all: $(NAME)

$(NAME): $(OBJ)
	ar rcs $@ $^

%.o: %.c
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

tests/%: tests/%.c $(NAME)
	$(CC) $(CFLAGS) $< -o $@ $(LDFLAGS) -L. -lmy

check: $(TEST_BIN)
	@for test in $(TEST_BIN); do ./$$test || exit 1; done

clean:
	$(RM) $(OBJ) $(OBJ:.o=.d)

fclean: clean
	$(RM) $(NAME) $(TEST_BIN)

re: fclean all

.PHONY: all check clean fclean re

-include $(OBJ:.o=.d)