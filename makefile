.PHONY: all clean

CFLAGS = -Wall -Wextra -std=c11 -DGNU_SOURCE

all: ringbuf_test

ringbuf_test: main.o ringbuf.o
	$(CC) $(CFLAGS) $^ -o $@ -lpthread
clean:
	rm ringbuf_test *.o
