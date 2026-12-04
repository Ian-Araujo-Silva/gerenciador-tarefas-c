CC = gcc
CFLAGS = -Wall -Wextra -std=c11

tarefas: src/main.c src/tarefas.c src/tarefas.h
	$(CC) $(CFLAGS) src/main.c src/tarefas.c -o tarefas

clean:
	rm -f tarefas tarefas.exe

.PHONY: clean
