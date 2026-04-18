/*
 * ============================================================
 * Trabalho Unidade I – Análise Empírica de Complexidade
 * Disciplina: Estruturas de Dados Básicos II
 * ============================================================
 * Algoritmos analisados:
 *   1. Insertion Sort  – O(n²) esperado
 *   2. Merge Sort      – O(n log n) esperado
 *   3. Quick Sort      – O(n log n) médio, O(n²) pior caso
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <fstream>
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <string>

using namespace std;
using namespace std::chrono;


//gera vetor aleatório

vector<int> gerarVetor(int n) {
    vector<int> v(n);
    for (int i = 0; i < n; i++)
        v[i] = rand() % (n * 10);
    return v;
}

//  1. INSERTION SORT – O(n²)
void insertionSort(vector<int>& v) {
    int n = (int)v.size();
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

//  2. MERGE SORT – O(n log n)
void merge(vector<int>& v, int esq, int meio, int dir) {
    vector<int> L(v.begin() + esq, v.begin() + meio + 1);
    vector<int> R(v.begin() + meio + 1, v.begin() + dir + 1);
    int i = 0, j = 0, k = esq;
    while (i < (int)L.size() && j < (int)R.size())
        v[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    while (i < (int)L.size()) v[k++] = L[i++];
    while (j < (int)R.size()) v[k++] = R[j++];
}

void mergeSort(vector<int>& v, int esq, int dir) {
    if (esq < dir) {
        int meio = esq + (dir - esq) / 2;
        mergeSort(v, esq, meio);
        mergeSort(v, meio + 1, dir);
        merge(v, esq, meio, dir);
    }
}

void mergeSortWrap(vector<int>& v) {
    if (!v.empty()) mergeSort(v, 0, (int)v.size() - 1);
}


//  3. QUICK SORT – O(n log n) médio
int particionar(vector<int>& v, int baixo, int alto) {
    int pivo = v[alto];
    int i = baixo - 1;
    for (int j = baixo; j < alto; j++)
        if (v[j] <= pivo) { i++; swap(v[i], v[j]); }
    swap(v[i + 1], v[alto]);
    return i + 1;
}

void quickSort(vector<int>& v, int baixo, int alto) {
    if (baixo < alto) {
        int pi = particionar(v, baixo, alto);
        quickSort(v, baixo, pi - 1);
        quickSort(v, pi + 1, alto);
    }
}

void quickSortWrap(vector<int>& v) {
    if ((int)v.size() > 1) quickSort(v, 0, (int)v.size() - 1);
}


//  Medição de tempo em MILISSEGUNDOS 
double medirTempo(const vector<int>& original,
                  void (*algoritmo)(vector<int>&),
                  int repeticoes = 5) {
    double total = 0.0;
    for (int r = 0; r < repeticoes; r++) {
        vector<int> copia(original);
        auto inicio = steady_clock::now();
        algoritmo(copia);
        auto fim = steady_clock::now();
        // nanoseconds -> milissegundos (double) – sem risco de zero
        total += duration<double, milli>(fim - inicio).count();
    }
    return total / repeticoes;
}


//  Salva CSV com os resultados
void salvarCSV(const vector<int>& tamanhos,
               const vector<double>& tI,
               const vector<double>& tM,
               const vector<double>& tQ) {
    ofstream csv("resultados.csv");
    csv << "n,insertion_ms,merge_ms,quick_ms\n";
    for (int i = 0; i < (int)tamanhos.size(); i++)
        csv << tamanhos[i] << ","
            << fixed << setprecision(4)
            << tI[i] << "," << tM[i] << "," << tQ[i] << "\n";
    csv.close();
    cout << "Arquivo salvo: resultados.csv\n";
}

//  Gera script Python para plotagem
void gerarPlot() {
    ofstream py("plot.py");
    py << "import csv, math, matplotlib\n"
       << "matplotlib.use('Agg')\n"
       << "import matplotlib.pyplot as plt\n\n"
       << "ns, ti, tm, tq = [], [], [], []\n"
       << "with open('resultados.csv') as f:\n"
       << "    next(f)\n"
       << "    for line in f:\n"
       << "        n,i,m,q = line.strip().split(',')\n"
       << "        ns.append(int(n)); ti.append(float(i))\n"
       << "        tm.append(float(m)); tq.append(float(q))\n\n"
       << "fig, axes = plt.subplots(1, 3, figsize=(15, 5))\n\n"
       << "def teoria(ns, ref_n, ref_t, tipo):\n"
       << "    if tipo == 'n2':  return [ref_t*(n/ref_n)**2 for n in ns]\n"
       << "    return [ref_t*(n*math.log2(n+1))/(ref_n*math.log2(ref_n+1)) for n in ns]\n\n"
       << "mid = len(ns)//2\n"
       << "configs = [\n"
       << "    (axes[0], ti, 'Insertion Sort', 'O(n2)',  'n2',  'red'),\n"
       << "    (axes[1], tm, 'Merge Sort',     'O(nlogn)','nln','green'),\n"
       << "    (axes[2], tq, 'Quick Sort',     'O(nlogn)','nln','purple'),\n"
       << "]\n"
       << "for ax, tempos, titulo, lbl, tipo, cor in configs:\n"
       << "    ax.plot(ns, tempos, 'o-', color=cor, label='Medido', lw=2)\n"
       << "    ax.plot(ns, teoria(ns,ns[mid],tempos[mid],tipo),\n"
       << "            '--', color='gray', label=lbl+' teorico', lw=1.5)\n"
       << "    ax.set_title(titulo, fontsize=13, fontweight='bold')\n"
       << "    ax.set_xlabel('n'); ax.set_ylabel('Tempo medio (ms)')\n"
       << "    ax.legend(); ax.grid(True, alpha=0.4)\n\n"
       << "plt.suptitle('Analise Empirica de Complexidade', fontsize=14, fontweight='bold')\n"
       << "plt.tight_layout()\n"
       << "plt.savefig('graficos.png', dpi=150, bbox_inches='tight')\n"
       << "print('Grafico salvo: graficos.png')\n";
    py.close();
    cout << "Script gerado: plot.py\n";
}

//  MAIN
int main() {
    srand(42); // semente fixa – mesmos vetores sempre

    vector<int> tamanhos = {500, 1000, 2000, 4000, 8000,
                            16000, 32000, 64000, 128000};

    vector<double> tInsertion, tMerge, tQuick;

    cout << "=======================================================\n";
    cout << "  Analise Empirica de Complexidade - Ordenacao\n";
    cout << "  (tempos em milissegundos)\n";
    cout << "=======================================================\n";
    cout << left
         << setw(10) << "n"
         << setw(20) << "Insertion (ms)"
         << setw(20) << "Merge (ms)"
         << setw(20) << "Quick (ms)" << "\n";
    cout << string(70, '-') << "\n";

    for (int n : tamanhos) {
        vector<int> base = gerarVetor(n);

        double tI = medirTempo(base, insertionSort, 5);
        double tM = medirTempo(base, mergeSortWrap, 5);
        double tQ = medirTempo(base, quickSortWrap, 5);

        tInsertion.push_back(tI);
        tMerge.push_back(tM);
        tQuick.push_back(tQ);

        cout << left
             << setw(10) << n
             << setw(20) << fixed << setprecision(3) << tI
             << setw(20) << tM
             << setw(20) << tQ << "\n";
    }

    cout << "\n";
    salvarCSV(tamanhos, tInsertion, tMerge, tQuick);
    gerarPlot();

    cout << "\nPara gerar os graficos execute:\n";
    cout << "  python plot.py\n";

    return 0;
}