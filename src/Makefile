CFLAGS = -Wall -Werror -g -I../lib
LDFLAGS = -L../lib -llist -Wl,-rpath,'$$ORIGIN/../lib'
TARGET = main

SRCS = main.c io.c menu.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o $(TARGET)

.PHONY: all clean