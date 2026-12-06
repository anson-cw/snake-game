CC = gcc
CFLAGS = -O2
LIBS = -static -lraylib -lopengl32 -lgdi32 -lwinmm -mwindows

all: Snake.exe

Snake.exe: main.c
	$(CC) main.c -o Snake.exe $(CFLAGS) $(LIBS)

clean:
	rm -f Snake.exe

.PHONY: all clean
