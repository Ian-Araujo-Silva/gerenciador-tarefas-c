# ✅ Gerenciador de Tarefas (C)
[![Testes](https://github.com/Ian-Araujo-Silva/gerenciador-tarefas-c/actions/workflows/testes.yml/badge.svg)](https://github.com/Ian-Araujo-Silva/gerenciador-tarefas-c/actions/workflows/testes.yml)

Lista de tarefas de linha de comando escrita em C, com prioridades e salvamento em arquivo.

## Funcionalidades

- Adicionar tarefas com prioridade **baixa**, **média** ou **alta**
- Listagem ordenada: pendentes primeiro, depois por prioridade
- Marcar como concluída, remover e limpar as concluídas
- Os dados ficam salvos em `tarefas.txt` entre uma execução e outra

## Como compilar

```bash
make
# ou, sem make:
gcc -Wall -std=c11 src/*.c -o tarefas
```

## Exemplo

```text
$ ./tarefas add "Estudar ponteiros" alta
Tarefa #1 adicionada.
$ ./tarefas add "Comprar cafe" baixa
Tarefa #2 adicionada.
$ ./tarefas add "Fazer lista de MD"
Tarefa #3 adicionada.
$ ./tarefas feito 2
Tarefa #2 concluida.
$ ./tarefas listar --todas
 [ ] #1   ALTA   Estudar ponteiros
 [ ] #3   MEDIA  Fazer lista de MD
 [x] #2   BAIXA  Comprar cafe

 2 pendente(s) de 3 tarefa(s)
```

## O que o código pratica

- `struct` e `enum` para modelar os dados
- Leitura e escrita de arquivo com `fopen`, `fgets`, `sscanf`, `fprintf`
- Ordenação com `qsort` e função de comparação
- Argumentos de linha de comando (`argc` / `argv`)
- Separação em módulo (`tarefas.h` / `tarefas.c`) e programa principal

## Testes

```bash
make test
```

Os testes cobrem adicionar, concluir, remover, ordenar, salvar e carregar tarefas, inclusive o caso de um ID removido não ser reaproveitado.
