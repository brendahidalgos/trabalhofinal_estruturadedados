# 📊 Análise Teórica e Experimental de Algoritmos de Ordenação

Estudo comparativo em **C++ (C++17)** sobre o funcionamento, a complexidade assintótica e o desempenho empírico de cinco algoritmos clássicos de ordenação interna: **Insertion Sort**, **Selection Sort**, **Bubble Sort**, **Merge Sort** e **Quick Sort**.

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

## 🗂️ Estrutura do Repositório

```text
├── main.cpp          # Implementação dos 5 algoritmos e suíte de benchmark em C++
├── relatorio.pdf     # Relatório técnico completo com pseudocódigos, gráficos e análise
└── README.md         # Documentação do projeto
```

---

## ⚙️ Como Compilar e Executar

### Pré-requisitos
* Compilador C++ com suporte ao padrão **C++17** ou superior (`g++`, `clang++` ou MSVC).

### Compilação e Execução via Terminal

```bash
# Clonar o repositório
git clone [https://github.com/seu-usuario/seu-repositorio.git](https://github.com/seu-usuario/seu-repositorio.git)
cd seu-repositorio

# Compilar (sem otimização, conforme ambiente de teste)
g++ -std=c++17 -O0 main.cpp -o benchmark

# Executar os experimentos
./benchmark
```

> **Nota:** Para testar com otimizações do compilador ativadas, substitua `-O0` por `-O2`.

---

## 🧪 Metodologia Experimental

* **Aferição de Tempo:** Biblioteca padrão `<chrono>` (`std::chrono::high_resolution_clock`), com resultados expressos em **milissegundos (ms)**.
* **Tamanhos de Entrada ($N$):** `1.000`, `5.000`, `10.000` e `30.000` elementos inteiros[cite: 5].
* **Cenários de Teste:**
  1. **Aleatório:** Valores gerados uniformemente no intervalo $[1, 10N]$ utilizando `std::mt19937` com semente fixa (`42`) para reprodutibilidade.
  2. **Crescente:** Vetor previamente ordenado $(1, 2, \dots, N)$.
  3. **Decrescente:** Vetor inversamente ordenado $(N, N-1, \dots, 1)$.
* **Protocolo:** Cada algoritmo recebe uma cópia idêntica do vetor base, executa **3 repetições** por cenário/tamanho para cálculo da média aritmética e tem sua saída validada automaticamente via `std::is_sorted`.

---

## 📈 Resultados Experimentais (Tempo Médio em `ms`)

### 1. Cenário Aleatório

| Tamanho ($N$) | Insertion Sort | Selection Sort | Bubble Sort | Merge Sort | Quick Sort |
| :---: | :---: | :---: | :---: | :---: | :---: |
| **1.000** | 2,6429 | 3,6629 | 7,5569 | 0,5964 | 0,1599 |
| **5.000** | 56,8835 | 62,8746 | 151,3401 | 2,2879 | 0,8288 |
| **10.000** | 167,0203 | 232,0428 | 634,0130 | 4,9136 | 1,7328 |
| **30.000** | 1504,0055 | 2127,4626 | 6073,3711 | 15,4534 | 5,6209[cite: 5] |

### 2. Cenário Crescente (Já Ordenado)

| Tamanho ($N$) | Insertion Sort | Selection Sort | Bubble Sort | Merge Sort | Quick Sort |
| :---: | :---: | :---: | :---: | :---: | :---: |
| **1.000** | 0,0082 | 2,5913 | 0,0044 | 0,3321 | 0,0292 |
| **5.000** | 0,0355 | 57,6079 | 0,0222 | 1,8926 | 0,1792 |
| **10.000** | 0,0716 | 229,5195 | 0,0445 | 3,6746 | 0,3800 |
| **30.000** | 0,2508 | 2112,8963 | 0,1374 | 11,8315 | 1,2207[cite: 5] |

### 3. Cenário Decrescente (Inversamente Ordenado)

| Tamanho ($N$) | Insertion Sort | Selection Sort | Bubble Sort | Merge Sort | Quick Sort |
| :---: | :---: | :---: | :---: | :---: | :---: |
| **1.000** | 3,3996 | 2,2003 | 7,2836 | 0,3368 | 0,0338 |
| **5.000** | 82,4416 | 54,6509 | 181,3987 | 1,7858 | 0,2044 |
| **10.000** | 331,6644 | 221,1362 | 735,9096 | 4,3737 | 0,5971 |
| **30.000** | 3099,4442 | 2933,9525 | 27558,9616 | 39,3178 | 1,8087[cite: 5] |

---

## 🔍 Principais Conclusões

* **Escalabilidade ($O(n \log n)$ vs. $O(n^2)$):** Para $N = 30.000$ em dados aleatórios, o **Quick Sort** (`5,62 ms`) e o **Merge Sort** (`15,45 ms`) foram centenas de vezes mais rápidos que os métodos quadráticos, especialmente o **Bubble Sort** (`6073,37 ms`)[cite: 5].
* **Adaptatividade:** Em vetores já ordenados (cenário crescente), **Bubble Sort** (`0,14 ms`) e **Insertion Sort** (`0,25 ms`) atingiram tempo linear $O(n)$, superando até os algoritmos de divisão e conquista[cite: 5]. Já o **Selection Sort** manteve custo quadrático constante (`~2,1 s`) em todos os cenários[cite: 5].
* **Localidade de Cache:** O **Quick Sort** superou o **Merge Sort** em todos os cenários testados por operar *in-place*, evitando a alocação e cópia de vetores auxiliares durante a recursão.


* **[Seu Nome Completo]** – *Implementação, experimentos e análise*
* **Disciplina:** Estrutura de Dados / Análise de Algoritmos
