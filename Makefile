CC = clang
CFLAGS = -Wall -Wextra

OBJS = main.o queue.o input.o fileio.o sort.o

lab3: $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o lab3

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) lab3