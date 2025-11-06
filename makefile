CC = gcc
CFLAGS = -Wall -Wextra -g -std=c11
TARGET = a6
SRCS = a6.c
OBJS = $(SRCS:.c=.o)
DEPS = a6.h

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

$(OBJS): $(SRCS) $(DEPS)
	$(CC) $(CFLAGS) -c $(SRCS) -o $(OBJS)

.PHONY: clean
clean:
	rm -f $(TARGET) $(OBJS)