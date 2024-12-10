CFLAGS = -Wall -Werror -Wextra
DEBUG_CFLAGS = -g3 -fsanitize=address
TARGET = my_mouse

SRC = my_mouse.c input.c walk_trough_labyrinth_functions.c

all: $(TARGET)

$(TARGET): $(SRC)
	gcc $(CFLAGS) -o $(TARGET) $(SRC)

debug: $(SRC)
	gcc $(CFLAGS) $(DEBUG_CFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f *.o

fclean: clean
	rm -f $(TARGET)

re: fclean all
