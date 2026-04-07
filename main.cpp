#include <iostream>
#include <chrono>
#include <vector>
#include <numeric>
//
using namespace std; 

int buscaBinaria(const vector<int>& v, int alvo){
    int meio;
    int inicio = 0;
    int fim = v.size()-1;
    
    while(inicio <= fim){
        meio = (inicio + fim)/2;
        
      if (v[meio] == alvo) {
          return meio; 
      } else if (v[meio] < alvo) {
          inicio = meio + 1; 
      } else {
          fim = meio - 1; 
      }
  }
  return -1;
}

int buscaSequencial(const vector<int>& v, int alvo){
    for (int i; i < v.size(); i++){
        if (v[i] == alvo){
            return i;
        }
    }
    return -1;
}

int main() {
    //criando o vetor
    vector<int> numeros;
    for(int i=0; i<10000000; i++){
    numeros.push_back(i);
    }
    //alvo
    int alvo = 10000000;
    
    
    
    // Marca o início
    auto inicio = chrono::high_resolution_clock::now();

    // --- Código que deseja medir ---
    buscaSequencial(numeros, alvo);

    // Marca o fim
    auto fim = chrono::high_resolution_clock::now();
    

    // Calcula a duração
    auto duracao = chrono::duration_cast<chrono::microseconds>(fim - inicio);

    cout << "Busca sequencial, Tempo de execução: " << duracao.count() << " microssegundos" << endl;
    
    // Marca o início2
    auto inicio2 = chrono::high_resolution_clock::now();

    // --- Código que deseja medir ---
    buscaSequencial(numeros, alvo);

    // Marca o fim
    auto fim2 = chrono::high_resolution_clock::now();
    

    // Calcula a duração
    auto duracao2 = chrono::duration_cast<chrono::microseconds>(fim2 - inicio2);

    cout << "Busca binaria, Tempo de execução: " << duracao2.count() << " microssegundos" << endl;
    
    
    return 0;
}