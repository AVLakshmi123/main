
CC ?= gcc
AR ?= ar

CFLAGS ?= -Wall

INCLUDE = -Iinclude

BUILD_DIR = build

OBJECT = $(BUILD_DIR)/add.o

LIBRARY = $(BUILD_DIR)/libadd.a

all: $(LIBRARY)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(OBJECT): src/add.c include/add.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(INCLUDE) -c src/add.c -o $(OBJECT)

$(LIBRARY): $(OBJECT)
	$(AR) rcs $(LIBRARY) $(OBJECT)

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean

