# PDV de Mercadinho em C

Trabalho prático da disciplina Programação Imperativa e Funcional (PIF).

## Descrição
Sistema de ponto de venda executado no terminal. Permite cadastrar e consultar produtos, controlar entradas no estoque, listar produtos, realizar vendas com vários itens, calcular troco e emitir relatório das vendas realizadas durante a execução.

**Os dados ficam somente na memória.** Ao fechar o programa, cadastros, estoque e relatório são reiniciados, conforme o enunciado.

## Como compilar
É necessário ter um compilador C, como o GCC. Na pasta do arquivo, execute:

```bash
gcc -std=c11 -Wall -Wextra -pedantic pdv.c -o pdv
```

No Windows, execute `pdv.exe`. No Linux/macOS, execute `./pdv`.

## Como usar
1. Escolha uma opção de 1 a 7 no menu.
2. Cadastre produtos informando código, nome, preço e quantidade inicial.
3. Use a opção 2 para registrar unidades recebidas.
4. Consulte ou liste o estoque pelas opções 3 e 4.
5. Na opção 5, informe os códigos e quantidades dos itens. Digite `0` para encerrar a inclusão. Informe o valor pago; se for menor que o total, o sistema solicitará outro valor.
6. Use a opção 6 para visualizar o resumo das vendas.
7. Escolha 7 para encerrar.

## Organização
O programa utiliza `struct Produto` e `struct ItemVenda`, vetores para produtos e carrinho, funções para cada operação e rotinas auxiliares para validar entradas e buscar produtos. Ponteiros são usados nas funções de leitura/conversão (`fgets`, `strtol` e `strtod`).
