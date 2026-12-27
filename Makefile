build:
	@mkdir -p bin
	@cc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude src/main.c -o bin/kriminoSh

run: build
	@./bin/kriminoSh
