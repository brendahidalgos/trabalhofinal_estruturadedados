# 📊 Análise Teórica e Experimental de Algoritmos de Ordenação

Estudo comparativo em **C++** sobre o funcionamento, a complexidade assintótica e o desempenho empírico de cinco algoritmos clássicos de ordenação interna: **Insertion Sort**, **Selection Sort**, **Bubble Sort**, **Merge Sort** e **Quick Sort**.

---

## 🎯 Objetivo do Projeto

Avaliar como diferentes estratégias algorítmicas (métodos simples quadráticos vs. divisão e conquista) respondem à variação do **tamanho da entrada ($N$)** e à **disposição inicial dos elementos** (aleatória, crescente e decrescente), medindo o tempo real de execução em milissegundos (`ms`).

---

## 🧠 Algoritmos Implementados e Complexidade

| Algoritmo | Estratégia | Melhor Caso | Caso Médio | Pior Caso | Espaço Auxiliar | Estável? |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: |
| **Insertion Sort** | Inserção ordenada incremental | $O(n)$ | $O(n^2)$ | $O(n^2)$ | $O(1)$ | Sim |
| **Selection Sort** | Seleção repetida do menor elemento | $O(n^2)$ | $O(n^2)$ | $O(n^2)$ | $O(1)$ | Não |
| **Bubble Sort** | Troca de adjacentes com parada antecipada | $O(n)$ | $O(n^2)$ | $O(n^2)$ | $O(1)$ | Sim |
| **Merge Sort** | Divisão recursiva e intercalação (*merge*) | $O(n \log n)$ | $O(n \log n)$ | $O(n \log n)$ | $O(n)$ | Sim |
| **Quick Sort** | Particionamento com pivô central (*in-place*) | $O(n \log n)$ | $O(n \log n)$ | $O(n^2)$ | $O(\log n)$ | Não |

---

## 🧪 Metodologia Experimental

* **Aferição de Tempo:** Biblioteca padrão `<chrono>` (`std::chrono::high_resolution_clock`), com resultados expressos em **milissegundos (ms)**.
* **Tamanhos de Entrada ($N$):** `1.000`, `5.000`, `10.000` e `30.000` elementos inteiros[cite: 5].
* **Cenários de Teste:**
  1. **Aleatório:** Valores gerados uniformemente no intervalo $[1, 10N]$ utilizando `std::mt19937` com semente fixa (`42`) para reprodutibilidade.
  2. **Crescente:** Vetor previamente ordenado $(1, 2, \dots, N)$.
  3. **Decrescente:** Vetor inversamente ordenado $(N, N-1, \dots, 1)$.
* **Protocolo:** Cada algoritmo recebe uma cópia idêntica do vetor base, executa **3 repetições** por cenário/tamanho para cálculo da média aritmética e tem sua saída validada automaticamente via `std::is_sorted`.

* **[Seu Nome Completo]** – *Implementação, experimentos e análise*
* **Disciplina:** Estrutura de Dados / Análise de Algoritmos
