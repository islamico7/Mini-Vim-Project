CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = minivim

SRCS = main.c history.c file_io.c buffer.c insert_mode.c normal_mode.c editor.c command_mode.c screen.c cursor.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

asan: CFLAGS += -g -fsanitize=address
asan: clean $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

%.o: %.c $(wildcard *.h)
	$(CC) $(CFLAGS) -c $< -o $@	

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe