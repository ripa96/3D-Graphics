CC = gcc
CFLAGS = -IC:/Library/SDL3/include -IC:/Library/glad/include
LDFLAGS =-LC:/Library/SDL3/lib

SRC = src/**.c
OUT = main.exe

all:
	$(CC) $(SRC) -o $(OUT) $(CFLAGS) $(LDFLAGS) -lSDL3 

clean:
	del $(OUT)