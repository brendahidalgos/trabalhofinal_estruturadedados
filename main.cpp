#include <algorithm>
#include <chrono>
#include <functional>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>
// 1. INSERTION SORT (Ordenação por Inserção)
void insertionSort(std::vector<int>& v) {
    int n = static_cast<int>(v.size());
    for (int i = 1; i < n; i++) {
        int chave = v[i];
        int j = i - 1;
        while (j >= 0 && v[j] > chave) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = chave;
    }
}
// 2. SELECTION SORT (Ordenação por Seleção)
void selectionSort(std::vector<int>& v) {
    int n = static_cast<int>(v.size());
    for (int i = 0; i < n - 1; i++) {
        int indiceMenor = i;
        for (int j = i + 1; j < n; j++) {
            if (v[j] < v[indiceMenor]) {
                indiceMenor = j;
            }
        }
        if (indiceMenor != i) {
            std::swap(v[i], v[indiceMenor]);
        }
    }
}
// 3. BUBBLE SORT (Ordenação por Flutuação com parada antecipada)
void bubbleSort(std::vector<int>& v) {
    int n = static_cast<int>(v.size());
    for (int i = 0; i < n - 1; i++) {
        bool trocou = false;
        for (int j = 0; j < n - 1 - i; j++) {
            if (v[j] > v[j + 1]) {
                std::swap(v[j], v[j + 1]);
                trocou = true;
            }
        }
        if (!trocou) {
            break;
        }
    }
}
// 4. MERGE SORT (Ordenação por Intercalação)
void intercalar(std::vector<int>& v, int inicio, int meio, int fim) {
    int n1 = meio - inicio + 1;
    int n2 = fim - meio;

    std::vector<int> esquerda(n1), direita(n2);
    for (int i = 0; i < n1; i++) esquerda[i] = v[inicio + i];
    for (int j = 0; j < n2; j++) direita[j] = v[meio + 1 + j];

    int i = 0, j = 0, k = inicio;
    while (i < n1 && j < n2) {
        if (esquerda[i] <= direita[j]) {
            v[k++] = esquerda[i++];
        } else {
            v[k++] = direita[j++];
        }
    }
    while (i < n1) v[k++] = esquerda[i++];
    while (j < n2) v[k++] = direita[j++];
}
void mergeSortRec(std::vector<int>& v, int inicio, int fim) {
    if (inicio >= fim) return;
    int meio = inicio + (fim - inicio) / 2;
    mergeSortRec(v, inicio, meio);
    mergeSortRec(v, meio + 1, fim);
    intercalar(v, inicio, meio, fim);
}

void mergeSort(std::vector<int>& v) {
    if (!v.empty()) {
        mergeSortRec(v, 0, static_cast<int>(v.size()) - 1);
    }
}
// 5. QUICK SORT (Ordenação Rápida - Particionamento com Pivô Central)
void quickSortRec(std::vector<int>& v, int inicio, int fim) {
    int i = inicio;
    int j = fim;
    int pivo = v[inicio + (fim - inicio) / 2];

    while (i <= j) {
        while (v[i] < pivo) i++;
        while (v[j] > pivo) j--;
        if (i <= j) {
            std::swap(v[i], v[j]);
            i++;
            j--;
        }
    }

    if (inicio < j) quickSortRec(v, inicio, j);
    if (i < fim) quickSortRec(v, i, fim);
}
void quickSort(std::vector<int>& v) {
    if (!v.empty()) {
        quickSortRec(v, 0, static_cast<int>(v.size()) - 1);
    }
}
// GERADORES DE ENTRADA E BENCHMARK
std::vector<int> gerarVetor(int n, const std::string& tipo) {
    std::vector<int> v(n);
    if (tipo == "Aleatorio") {
        std::mt19937 gen(42); // Semente fixa para reprodutibilidade
        std::uniform_int_distribution<int> dist(1, n * 10);
        for (int i = 0; i < n; i++) v[i] = dist(gen);
    } else if (tipo == "Crescente") {
        for (int i = 0; i < n; i++) v[i] = i + 1;
    } else if (tipo == "Decrescente") {
        for (int i = 0; i < n; i++) v[i] = n - i;
    }
    return v;
}
double medirTempoMedioMs(const std::function<void(std::vector<int>&)>& algoritmo,
                         const std::vector<int>& base,
                         int repeticoes) {
    double somaMs = 0.0;
    for (int r = 0; r < repeticoes; r++) {
        std::vector<int> copia = base; // Garante entrada idêntica
        auto inicio = std::chrono::high_resolution_clock::now();
        algoritmo(copia);
        auto fim = std::chrono::high_resolution_clock::now();

        if (!std::is_sorted(copia.begin(), copia.end())) {
            std::cerr << "ERRO: Vetor nao foi ordenado corretamente!\n";
        }

        std::chrono::duration<double, std::milli> duracao = fim - inicio;
        somaMs += duracao.count();
    }
    return somaMs / repeticoes;
}
int main() {
    const std::vector<int> tamanhos = {1000, 5000, 10000, 30000};
    const std::vector<std::string> cenarios = {"Aleatorio", "Crescente", "Decrescente"};
    const int repeticoes = 3;

    struct AlgoritmoInfo {
        std::string nome;
        std::function<void(std::vector<int>&)> funcao;
    };

    std::vector<AlgoritmoInfo> algoritmos = {
        {"Insertion Sort", insertionSort},
        {"Selection Sort", selectionSort},
        {"Bubble Sort",    bubbleSort},
        {"Merge Sort",     mergeSort},
        {"Quick Sort",     quickSort}
    };

    std::cout << std::fixed << std::setprecision(4);

    for (const auto& cenario : cenarios) {
        std::cout << "CENARIO: " << cenario << " (Media de " << repeticoes << " execucoes - Tempo em ms)\n";
        std::cout << std::left << std::setw(12) << "Tamanho (N)";
        for (const auto& alg : algoritmos) {
            std::cout << std::right << std::setw(16) << alg.nome;
        }
        std::cout << "\n-----------------------------------------------------------------------------------------------\n";

        for (int n : tamanhos) {
            std::vector<int> base = gerarVetor(n, cenario);
            std::cout << std::left << std::setw(12) << n;
            for (const auto& alg : algoritmos) {
                double tempo = medirTempoMedioMs(alg.funcao, base, repeticoes);
                std::cout << std::right << std::setw(16) << tempo;
            }
            std::cout << "\n";
        }
    }
    return 0;
}