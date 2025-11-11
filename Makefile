CC = gcc
CFLAGS = -Wall -Wextra -O2
TARGET = led4
OBJS = led4.o led8.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

led4.o: led4.c led8.h
	$(CC) $(CFLAGS) -c led4.c

led8.o: led8.c led8.h
	$(CC) $(CFLAGS) -c led8.c

clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: all clean
