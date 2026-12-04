CC = gcc
CFLAGS = -Wall -Wextra -std=c11

tarefas: src/main.c src/tarefas.c src/tarefas.h
	$(CC) $(CFLAGS) src/main.c src/tarefas.c -o tarefas

test: src/tarefas.c tests/testes.c src/tarefas.h
	$(CC) $(CFLAGS) src/tarefas.c tests/testes.c -o testes && ./testes

clean:
	rm -f tarefas tarefas.exe testes testes.exe

.PHONY: test clean
