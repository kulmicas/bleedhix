# Build everything.
CC ?= clang
CFLAGS := -O2 -Wall
SRC = $(wildcard src/*.c)
OBJ = $(patsubst src/%.c,build/%.o,$(SRC))

ifeq ($(DEBUG),1)
CFLAGS += -g
else
CFLAGS += -DNDEBUG
endif

.PHONY: all clean

all: app

app: $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

build/%.o: src/%.c | build
	@echo "building $<"
	$(CC) $(CFLAGS) -c -o $@ $<

build:
	mkdir -p $@

clean:
	rm -rf build app

-include local.mk
