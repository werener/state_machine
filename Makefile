.PHONY: clean run report test

CC=gcc -std=c17

TARGET_NAME=main

FLAGS_COMMON= -Wall -Wextra -Iinclude
FLAGS_PEDANTIC=-Wpedantic -Wnull-dereference -Wcast-align \
	-Wduplicated-cond -Wduplicated-branches -Wlogical-op \
	-Wswitch-default -Wswitch-enum -Wfloat-equal \
	-Wshadow -Wconversion -Wsign-conversion -Wdouble-promotion
TEST_TARGETS=src/safe_state_machine.c

all:
	@mkdir -p build
	$(CC) src/*.c $(FLAGS_COMMON) -o build/main
run: all
	./build/main
clean:
	rm -rf build/*
test:
	@mkdir -p build
	$(CC) tests/*.c $(TEST_TARGETS) $(FLAGS_COMMON) -lcunit -o build/test
	./build/test

report:
	$(CC) src/*.c $(FLAGS_COMMON) $(FLAGS_PEDANTIC) -o build/main 
	