# Fruit Linked List 🍍

3 programas em C para o processamento de dados de frutas:
* `id`: chave única de identificação
* `nome`: nome da fruta

Armazenamento dos dados em memória heap por lista encadeada sempre ordenada crescentemente pelo campo chave dos elementos.

### Visão geral:

`frutas.txt` → **gerador** → `frutas.bin` → **editor** → `frutas_novo.bin` → **exportador** → `frutas_novo.txt`

## 🍊 `Lista.c` e `Lista.h`

Definição da estrutura dos dados das frutas, da lista encadeada e funções de inserção, remoção, busca, verificação se um id já existe e desalocar memória da lista encadeada; a serem utilizadas pelo **gerador**, **editor** e **exportador**.

## 🍎 Gerador (`gerador/gerador.c`)
* Lê os dados de um arquivo texto
* Armazena internamente esses dados em memória heap
* Grava esses dados em um arquivo binário

## 🍓 Editor (`editor/editor.c`)
* Lê dados de um arquivo binário
* Armazena internamente esses dados em memória heap
* Permite que o usuário realize operações sobre esses dados:
    - **Inserir** novos dados
    - **Remover** dados
    - **Buscar** e exibir dados
* Gera um novo arquivo binário com os dados atualizados. Essa geração pode ocorrer a qualquer momento da execução do Editor (a pedido do usuário), bem como no final da execução (obrigatoriamente, desde que os dados em memória tenham sido atualizados desde a última geração do arquivo binário).

## 🍉 Exportador (`exportador/exportador.c`)
* Lê dados de um arquivo binário
* Gera um arquivo texto contendo os dados, no mesmo formato do arquivo lido de entrada pelo **gerador**

| **Observação:** o nome dos arquivos texto e binário são fornecidos aos programas como parâmetros de execução

## Como rodar:
🍊 **lista**

`gcc -c -o lista.o lista.c`

🍎 **gerador**

`gcc -o gerador gerador/gerador.c lista.o`

`gerador frutas.txt frutas.bin`

🍓 **editor**

`gcc -o editor editor/editor.c lista.o`

`editor frutas.bin frutas_novo.bin`

🍉 **exportador**

`gcc -o exportador exportador/exportador.c lista.o`

`exportador frutas_novo.bin frutas_novo.txt`
