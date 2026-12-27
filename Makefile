CC = gcc

CFLAGS_ALL = -Wall -Wextra -Wno-unused-parameter -I./include -Ilib -L./lib -lSDL3 -lSDL3_ttf -lm

SOURCES = src/main.c

release: $(SOURCES)
	mkdir -p ./bin ./bin/release
	$(CC) -o ./bin/release/symphony $(SOURCES) $(CFLAGS_ALL) $(CFLAGS_RELEASE) -O3

debug: $(SOURCES)
	mkdir -p ./bin ./bin/debug
	$(CC) -o ./bin/debug/symphony $(SOURCES) $(CFLAGS_ALL) $(CFLAGS_RELEASE) -g

clean:
	rm ./bin/release/symphony ./bin/debug/symphony