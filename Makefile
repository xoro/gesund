CC=cc
CFLAGS=-std=c11 -Wall -Wextra -O2
TARGET=gesundheit

all: $(TARGET)

$(TARGET): gesundheit.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(TARGET)