CC=clang 
CFLAGS= -Wall -02

INCLUDES=Iincludes
SOURCE=src/main.c src/window.c src/game.c src/audio.c src/texture.c src/radio.c
TARGET=exec.o
LINK=-lSDL2 -lSDL2_image -lSDL2_mixer

build: 
	$(CC) -$(INCLUDES) $(SOURCE) -o $(TARGET) $(LINK)

run:
	./$(TARGET)

clean:
	rm $(TARGET)