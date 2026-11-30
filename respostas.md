EP3 - Introdução à Análise de Algoritmos
Algoritmo aproximativo para o Problema do Caixeiro Viajante

Os dois programas entregues em ep3.zip foram copiados literalmente do site
GeeksforGeeks, em C++. Só foi acrescentado um comentário inicial com a fonte
e a data de acesso (30/11/2026). O arquivo tsp_aprox.cpp contém o algoritmo
aproximativo e o arquivo tsp_forca_bruta.cpp contém o algoritmo de tentativa
e erro usado na questão 5.


1. Que algoritmo aproximativo você implementou? Apresente links para as
referências que usou.

Foi implementada a 2-aproximação por árvore geradora mínima para o Problema
do Caixeiro Viajante métrico. Na literatura ela aparece como APPROX-TSP-TOUR
(CLRS), como algoritmo de Rosenkrantz, Stearns e Lewis e como
"twice-around-the-tree". O algoritmo constrói uma árvore geradora mínima com
o algoritmo de Prim, percorre essa árvore em pré-ordem a partir do vértice 0
e visita as cidades nessa ordem, voltando ao início. O código usado é a
versão em C++ da seção "Using Minimum Spanning Tree - 2 Approximate
Algorithm" do artigo do GeeksforGeeks. Nessa versão, o Prim usa uma fila de
prioridade e a pré-ordem é obtida por busca em profundidade.

Referências:
GeeksforGeeks, "Approximate solution for Travelling Salesman Problem using MST" (fonte do código): https://www.geeksforgeeks.org/approximate-solution-for-travelling-salesman-problem-using-mst/
Cormen, Leiserson, Rivest e Stein, Introduction to Algorithms, 4a ed., MIT Press, 2022, seção 35.2.1: https://mitpress.mit.edu/9780262046305/introduction-to-algorithms/
Carvalho et al., Uma Introdução Sucinta a Algoritmos de Aproximação, IME-USP, 2001, seção 2.4: https://users.ime.usp.br/~pf/APPROX/livro.pdf
Rosenkrantz, Stearns e Lewis, "An Analysis of Several Heuristics for the Traveling Salesman Problem", SIAM Journal on Computing 6(3), 1977: https://doi.org/10.1137/0206041
Boost Graph Library, função metric_tsp_approx_tour (outra implementação do mesmo algoritmo): https://github.com/boostorg/graph/blob/develop/include/boost/graph/metric_tsp_approx.hpp


2. Qual é a estimativa de erro do algoritmo? Explique e apresente links para
as referências que usou.

O algoritmo é uma 2-aproximação: o circuito devolvido custa no máximo o
dobro do circuito ótimo. A garantia exige custos simétricos que satisfaçam a
desigualdade triangular, c(i,k) <= c(i,j) + c(j,k). A prova tem três passos.

Primeiro, retirando uma aresta do circuito ótimo sobra uma árvore geradora.
Por isso, o peso da árvore geradora mínima T não passa do custo ótimo.

Segundo, o passeio completo em T passa duas vezes por cada aresta e custa
2 x custo(T).

Terceiro, o circuito em pré-ordem é esse passeio com os vértices repetidos
pulados. Pela desigualdade triangular, cada atalho não aumenta o custo.

Logo, custo(circuito) <= 2 x custo(T) <= 2 x ótimo. O fator 2 é justo, pois
existem instâncias em que a razão se aproxima de 2. No caso geral, sem a
desigualdade triangular, não existe aproximação polinomial por fator
constante, a menos que P = NP.

O código copiado não verifica a desigualdade triangular. A função
triangleInequality() existe, mas a chamada dela em tsp() está comentada. A
matriz de 4 cidades da questão 5, por exemplo, viola a desigualdade:
c(1,2) = 35, mas c(1,0) + c(0,2) = 25. Nessa matriz a árvore pesa 45 e o
circuito devolvido custa 95, mais que o dobro da árvore (90). Mesmo assim, o
resultado fica perto do ótimo, que é 80.

Referências:
GeeksforGeeks, mesmo artigo, seção "How is algorithm 2-approximate?": https://www.geeksforgeeks.org/approximate-solution-for-travelling-salesman-problem-using-mst/
CLRS, teoremas 35.2 (fator 2) e 35.3 (caso geral): https://mitpress.mit.edu/9780262046305/introduction-to-algorithms/
Carvalho et al., seção 2.4, teorema 2.4 e exercício 2.10: https://users.ime.usp.br/~pf/APPROX/livro.pdf
Slides de Análise de Algoritmos do IME-USP (Cristina G. Fernandes), "2-aproximação p/ o TSP Métrico": https://users.ime.usp.br/~cris/aulas/18_1_6711/slides/aula20.pdf
Sahni e Gonzalez, "P-Complete Approximation Problems", Journal of the ACM 23(3), 1976: https://doi.org/10.1145/321958.321975
Wikipedia, "Travelling salesman problem": https://en.wikipedia.org/wiki/Travelling_salesman_problem


3. Explique o algoritmo. Apresente links para as referências que usou.

A entrada é uma matriz cost de n x n inteiros, escrita no main, em que
cost[i][j] é o custo de ir da cidade i à cidade j. O programa segue estes
passos:

createList transforma a matriz em listas de adjacência e ignora os custos
iguais a 0, como os da diagonal.

findMST executa o algoritmo de Prim a partir do vértice 0. Uma fila de
prioridade guarda triplas (custo, vértice, pai). A cada passo sai da fila a
tripla de menor custo. Se o vértice ainda não está na árvore, ele entra junto
com a aresta até o pai, e as arestas para os vizinhos fora da árvore entram
na fila. Triplas de vértices que já estão na árvore são descartadas.

approximateTSP monta a árvore e chama eulerianCircuit. Apesar do nome, essa
função é uma busca em profundidade que anota cada vértice na primeira visita,
ou seja, gera a pré-ordem. Isso equivale a dar a volta completa na árvore e
pular os vértices repetidos. Depois o circuito é fechado no vértice 0.

tourCost soma os custos das arestas do circuito. O programa imprime apenas
esse custo.

Exemplo com a matriz de 4 cidades (linhas: 0 10 15 20 / 10 0 35 25 /
15 35 0 30 / 20 25 30 0): o Prim escolhe as arestas 0-1, 0-2 e 0-3, e a
árvore pesa 45. A pré-ordem é 0 1 2 3, e o circuito 0-1-2-3-0 custa
10 + 35 + 30 + 20 = 95. O ótimo, encontrado pela força bruta, é 0-1-3-2-0,
com custo 80.

Referências:
GeeksforGeeks, "Approximate solution for Travelling Salesman Problem using MST": https://www.geeksforgeeks.org/approximate-solution-for-travelling-salesman-problem-using-mst/
CLRS, seção 35.2.1 (APPROX-TSP-TOUR) e capítulo 21 (algoritmo de Prim): https://mitpress.mit.edu/9780262046305/introduction-to-algorithms/
Carvalho et al., seção 2.4, algoritmo TSPM-RSL: https://users.ime.usp.br/~pf/APPROX/livro.pdf
Paulo Feofiloff, "Algoritmo de Prim": https://users.ime.usp.br/~pf/algoritmos_para_grafos/aulas/prim.html
Wikipedia, "Prim's algorithm": https://en.wikipedia.org/wiki/Prim%27s_algorithm


4. Qual a complexidade de tempo e de espaço do algoritmo? Apresente links
para as referências que usou.

Seja n o número de cidades. Como o grafo é completo, as listas de adjacência
têm n(n-1) entradas, e createList gasta O(n²).

No Prim, cada vértice que entra na árvore insere na fila uma tripla por
vizinho ainda fora dela. São n(n-1)/2 inserções e remoções, cada uma
O(log n), o que dá O(n² log n). A busca em profundidade na árvore custa O(n).
O cálculo dos custos do circuito custa O(n²), porque, para cada aresta, o
custo é procurado na lista do vértice.

O tempo total é O(n² log n). O espaço é O(n²), dominado pela matriz, pelas
listas de adjacência e pela fila de prioridade. Os demais vetores e a pilha
de recursão ocupam O(n).

O GeeksforGeeks informa O(n³) porque conta a função triangleInequality().
A chamada dessa função está comentada, então ela não é executada; se fosse,
ela teria quatro laços aninhados e custaria O(n⁴). Com o Prim implementado
por vetor de chaves sobre a matriz, o algoritmo todo custaria O(n²). A força
bruta, para comparação, testa as (n-1)! ordens de visita, com tempo O(n!) e
espaço auxiliar O(n).

Referências:
GeeksforGeeks, mesmo artigo, seções "Time Complexity" e "Space Complexity": https://www.geeksforgeeks.org/approximate-solution-for-travelling-salesman-problem-using-mst/
GeeksforGeeks, "Traveling Salesman Problem (TSP) Implementation" (complexidade da força bruta): https://www.geeksforgeeks.org/dsa/traveling-salesman-problem-tsp-implementation/
CLRS, seção 35.2.1 e capítulo 21 (Prim com heap custa O(E log V)): https://mitpress.mit.edu/9780262046305/introduction-to-algorithms/
Paulo Feofiloff, "Algoritmo de Prim" (versão com fila de prioridade): https://users.ime.usp.br/~pf/algoritmos_para_grafos/aulas/prim.html
cppreference, std::priority_queue (inserção e remoção em tempo logarítmico): https://en.cppreference.com/w/cpp/container/priority_queue


5. Apresente um exemplo de compilação e uso do algoritmo e uma comparação com
o algoritmo de tentativa e erro ou justifique não ter feito este item.

Compilação:
g++ -O2 -std=c++17 -o tsp_aprox tsp_aprox.cpp
g++ -O2 -std=c++17 -o tsp_forca_bruta tsp_forca_bruta.cpp

Os programas não leem arquivos: a entrada é a matriz cost do main. O comando
./tsp_aprox imprime 3000, que é o resultado do exemplo de 3 cidades do
artigo. O comando ./tsp_forca_bruta imprime 80, que é o resultado do exemplo
de 4 cidades.

Para comparar os dois na mesma instância, cada um foi rodado também com a
matriz do outro, trocando apenas a matriz do main em uma cópia do arquivo.
Com 3 cidades, os dois dão 3000, ou seja, o aproximativo acha o ótimo. Com 4
cidades, o aproximativo dá 95 e a força bruta dá 80, uma razão de 1,19.

Quanto ao tempo, a força bruta testa (n-1)! ordens: 362.880 com 10 cidades,
cerca de 479 milhões com 13 e cerca de 1,2 x 10^17 com 20. Por isso ela se
torna inviável já com poucas dezenas de cidades. O aproximativo cresce como
n² log n e continua viável para milhares de cidades, mas não garante o
ótimo.

Referências:
GeeksforGeeks, "Approximate solution for Travelling Salesman Problem using MST": https://www.geeksforgeeks.org/approximate-solution-for-travelling-salesman-problem-using-mst/
GeeksforGeeks, "Traveling Salesman Problem (TSP) Implementation": https://www.geeksforgeeks.org/dsa/traveling-salesman-problem-tsp-implementation/
cppreference, std::next_permutation (usado pela força bruta): https://en.cppreference.com/w/cpp/algorithm/next_permutation
Wikipedia, "Travelling salesman problem", seção "Exact algorithms": https://en.wikipedia.org/wiki/Travelling_salesman_problem


6. Envie o código-fonte em um arquivo zip.

O arquivo ep3.zip contém tsp_aprox.cpp e tsp_forca_bruta.cpp. Os dois foram
copiados do GeeksforGeeks, e a fonte está indicada no comentário inicial de
cada arquivo.
