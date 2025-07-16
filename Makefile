CC := gcc
CFLAGS := -Wall -Werror -g

DIR := ${CURDIR}

SRCS := $(shell find $(DIR) -name '*.c')
OBJS := $(SRCS:.c=.o)

TARGET := addrbook

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $^ -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS) $(TARGET)

.PHONY: all clean