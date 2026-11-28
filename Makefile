.PHONY: clean run report

CC=gcc -std=c17

TARGET_NAME=main

FLAGS_COMMON= -Wall -Wextra 
FLAGS_PEDANTIC=-Wpedantic -Wnull-dereference -Wcast-align \
	-Wduplicated-cond -Wduplicated-branches -Wlogical-op \
	-Wswitch-default -Wswitch-enum -Wfloat-equal \
	-Wshadow -Wconversion -Wsign-conversion -Wdouble-promotion \

all:
	@mkdir -p build
	$(CC) src/*.c $(FLAGS_COMMON) -Iinclude -o build/main
run: all
	./build/main
clean:
	rm -rf build/*

report:
	$(CC) src/*.c $(FLAGS_COMMON) $(FLAGS_PEDANTIC) -Iinclude -o build/main 
	