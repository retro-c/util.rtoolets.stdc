
debugObjects = \
	./debug/util.o \
	./debug/crc.o \
	./debug/hex.o \
	./debug/main.o

releaseObjects = \
	./release/util.o \
	./release/crc.o \
	./release/hex.o \
	./release/main.o

.PHONY: all
.PHONY: debug
.PHONY: release
.PHONY: clean

all: ./debug/rtoolets ./release/rtoolets

debug: ./debug/rtoolets

release: ./release/rtoolets

clean:
	rm -f ./debug/* ./release/*

./debug/rtoolets: $(debugObjects)
	mkdir -p ./debug
	gcc -o ./debug/rtoolets $(debugObjects)

$(debugObjects): ../../src/def.h ../../src/util.h

./debug/util.o: ../../src/util.c
	mkdir -p ./debug
	gcc -Wall -std=c99 -pedantic-errors \
	-o ./debug/util.o -c ../../src/util.c

./debug/crc.o: ../../src/crc.c ../../src/crc.h
	mkdir -p ./debug
	gcc -Wall -std=c99 -pedantic-errors \
	-o ./debug/crc.o -c ../../src/crc.c

./debug/hex.o: ../../src/hex.c ../../src/hex.h
	mkdir -p ./debug
	gcc -Wall -std=c99 -pedantic-errors \
	-o ./debug/hex.o -c ../../src/hex.c

./debug/main.o: ../../src/main.c \
	../../src/crc.h \
	../../src/hex.h
	mkdir -p ./debug
	gcc -Wall -std=c99 -pedantic-errors \
	-o ./debug/main.o -c ../../src/main.c

./release/rtoolets: $(releaseObjects)
	mkdir -p ./release
	gcc -o ./release/rtoolets $(releaseObjects)

$(releaseObjects): ../../src/def.h ../../src/util.h

./release/util.o: ../../src/util.c
	mkdir -p ./release
	gcc -Wall -std=c99 -pedantic-errors -DNDEBUG \
	-o ./release/util.o -c ../../src/util.c

./release/crc.o: ../../src/crc.c ../../src/crc.h
	mkdir -p ./release
	gcc -Wall -std=c99 -pedantic-errors -DNDEBUG \
	-o ./release/crc.o -c ../../src/crc.c

./release/hex.o: ../../src/hex.c ../../src/hex.h
	mkdir -p ./release
	gcc -Wall -std=c99 -pedantic-errors -DNDEBUG \
	-o ./release/hex.o -c ../../src/hex.c

./release/main.o: ../../src/main.c \
	../../src/crc.h \
	../../src/hex.h
	mkdir -p ./release
	gcc -Wall -std=c99 -pedantic-errors -DNDEBUG \
	-o ./release/main.o -c ../../src/main.c
