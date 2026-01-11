CC = gcc
CFLAGS =
LIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
OBJS = raycaster_dda.o arena_utility.o darray_utility.o
OUT = raycast

$(OUT): $(OBJS)
	$(CC) -o $(OUT) $(OBJS) $(LIBS)

raycaster_dda.o: raycaster_dda.c
	$(CC) -c raycaster_dda.c

arena_utility.o: arena_utility.c
	$(CC) -c arena_utility.c

darray_utility.o: darray_utility.c
	$(CC) -c darray_utility.c

run: $(OUT)
	./$(OUT)

clean:
	rm -f $(OBJS) $(OUT)
