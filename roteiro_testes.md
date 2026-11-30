# Roteiro de testes — PDV de Mercadinho

**Preparação:** compile e execute o programa. Os dados ficam apenas durante a execução. Para começar do zero, encerre e abra novamente.

| Nº | Cenário | Passos / dados de entrada | Resultado esperado |
|---|---|---|---|
| 1 | Cadastro válido | Opção 1; código `101`; nome `Arroz 1kg`; preço `7,50`; estoque `10`. Depois, opção 4 e código `101`. | Cadastro concluído; consulta mostra os dados informados. |
| 2 | Código duplicado | Tente cadastrar outro produto com código `101`. | O sistema informa que o código já existe e não cadastra o segundo produto. |
| 3 | Entrada em estoque | Opção 2; código `101`; quantidade `5`. Depois, liste o estoque. | Estoque do Arroz passa de 10 para 15 unidades. |
| 4 | Código inexistente | Opção 4; informe código `999`. Repita na opção 2. | Informa que o produto não foi encontrado e não altera os dados. |
| 5 | Estoque baixo | Cadastre produto com estoque inicial `3` e use a opção 3. | O produto aparece com a indicação `ESTOQUE BAIXO!`. |
| 6 | Venda de vários itens | Cadastre Café (R$ 5,00; estoque 10) e Leite (R$ 6,00; estoque 10). Venda Café x2 e Leite x1; pagamento R$ 20,00. | Total R$ 16,00; troco R$ 4,00; estoques passam a 8 e 9; venda aparece no relatório. |
| 7 | Estoque insuficiente | Com estoque de Café igual a 8, tente vender 9 unidades. | Informa estoque insuficiente e não adiciona a quantidade ao carrinho. |
| 8 | Pagamento menor que o total | Faça uma venda de R$ 10,00; informe R$ 8,00 e depois R$ 10,00. | Informa que faltam R$ 2,00, solicita novo pagamento e finaliza com troco de R$ 0,00. |
| 9 | Relatório sem vendas | Reinicie, cadastre um produto e selecione a opção 6 sem vender. | Mostra zero vendas, arrecadação R$ 0,00 e informa que ainda não há vendas. |

## Observações para a demonstração
- Faça os testes na mesma execução para demonstrar atualização de estoque e relatório.
- O sistema aceita preço com vírgula ou ponto decimal.
- Para encerrar a inclusão de itens, digite o código `0`.
- O relatório considera as vendas desde que o programa foi iniciado.
