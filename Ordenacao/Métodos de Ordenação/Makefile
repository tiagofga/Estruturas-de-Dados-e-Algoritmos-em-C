.RECIPEPREFIX := >
CC          := gcc
CCFLAGS     := -pedantic-errors -Wall -Wextra -Werror
LDFLAGS     := -lm
BUILD       := ./build
OBJ_DIR     := $(BUILD)/objects
APP_DIR     := $(BUILD)
TARGET      := app
TEST_TARGET := test_runner
FAIL_TARGET := test_alloc_failure
FAIL_OBJECT := $(OBJ_DIR)/tests/alloc_failure/test_alloc_failure.o
FAIL_SRC    := tests/alloc_failure/test_alloc_failure.c
INCLUDE     := -Iinclude/ -I../../include
SRC         := $(wildcard src/*.c)
TEST_SRC    := $(wildcard tests/*.c)

ALL_OBJECTS  := $(SRC:%.c=$(OBJ_DIR)/%.o)
TEST_OBJECTS := $(TEST_SRC:%.c=$(OBJ_DIR)/%.o)
LIB_OBJECTS  := $(filter-out $(OBJ_DIR)/src/main.o, $(ALL_OBJECTS))

all: build $(APP_DIR)/$(TARGET)

$(OBJ_DIR)/%.o: %.c
>@mkdir -p $(@D)
>$(CC) $(CCFLAGS) $(INCLUDE) -o $@ -c $<

$(APP_DIR)/$(TARGET): $(ALL_OBJECTS)
>@mkdir -p $(@D)
>$(CC) $(CCFLAGS) $(INCLUDE) $(LDFLAGS) -o $@ $^

test: build $(APP_DIR)/$(TEST_TARGET) $(APP_DIR)/$(FAIL_TARGET)
>$(APP_DIR)/$(TEST_TARGET)
>$(APP_DIR)/$(FAIL_TARGET)

$(APP_DIR)/$(FAIL_TARGET): $(LIB_OBJECTS) $(FAIL_OBJECT)
>@mkdir -p $(@D)
>$(CC) $(CCFLAGS) $(INCLUDE) -o $@ $^ $(LDFLAGS) -Wl,--wrap=malloc

$(APP_DIR)/$(TEST_TARGET): $(LIB_OBJECTS) $(TEST_OBJECTS)
>@mkdir -p $(@D)
>$(CC) $(CCFLAGS) $(INCLUDE) $(LDFLAGS) -o $@ $^

.PHONY: all build clean debug release run test sanitize

build:
>@mkdir -p $(APP_DIR)
>@mkdir -p $(OBJ_DIR)

sanitize: build
>$(CC) $(CCFLAGS) -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer $(INCLUDE) -o $(APP_DIR)/test_sanitize src/ordenacao.c $(TEST_SRC) $(LDFLAGS)
>$(APP_DIR)/test_sanitize
>$(CC) $(CCFLAGS) -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer $(INCLUDE) -o $(APP_DIR)/test_alloc_failure_sanitize src/ordenacao.c $(FAIL_SRC) $(LDFLAGS) -Wl,--wrap=malloc
>$(APP_DIR)/test_alloc_failure_sanitize

debug: CCFLAGS += -DDEBUG -g
debug: all

release: CCFLAGS += -O3
release: all

clean:
>-@rm -rvf $(OBJ_DIR)/*
>-@rm -rvf $(APP_DIR)/*

run: all
>./$(BUILD)/$(TARGET)
