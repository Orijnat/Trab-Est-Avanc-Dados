# Trab-Est-Avanc-Dados

## Sobre o Projeto
Este repositório contém a implementação e análise desenvolvida para a disciplina de Estruturas Avançadas de Dados. O foco do trabalho é a comparação prática entre duas estruturas de árvores binárias de busca balanceadas: a Árvore AVL e a Árvore Rubro-Negra (Red-Black).

## Tecnologias Utilizadas
* Linguagem: C
* Conceitos abordados: Alocação dinâmica de memória, manipulação de ponteiros e estruturas de dados não lineares.

## Análise de Desempenho
O sistema foi submetido a testes com blocos de 10.000 operações (inserções, consultas e remoções) para avaliar o tempo de resposta de cada estrutura. Os tempos médios obtidos foram:

* Árvore Rubro-Negra: ~3ms
* Árvore AVL: ~6ms

### Decisão Arquitetural: Árvore AVL
Apesar da Árvore Rubro-Negra ter apresentado um tempo menor nos testes, a Árvore AVL foi a estrutura escolhida para a implementação do sistema atual. A justificativa baseia-se nos seguintes pontos:

1. Diferença prática: Para a carga testada de 10.000 operações, uma diferença de 3 milissegundos não representa um impacto perceptível no sistema.
2. Manutenção e legibilidade: A lógica de balanceamento da AVL é mais direta. O código resulta mais legível, o que facilita a compreensão, a depuração e a manutenção.
3. Complexidade: As múltiplas regras de coloração da árvore Rubro-Negra tornam a implementação mais complexa. Caso o sistema cresça e continue exigindo tempos de resposta baixos, a adoção da Árvore Rubro-Negra será reavaliada.

## Como Compilar e Executar

1. Clone o repositório:
```bash
   git clone [https://github.com/Orijnat/Trab-Est-Avanc-Dados.git](https://github.com/Orijnat/Trab-Est-Avanc-Dados.git)
