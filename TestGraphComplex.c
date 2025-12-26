#include <assert.h>
#include <stdlib.h>

#include "Graph.h"
#include "IndicesSet.h"

int main(void) {
    // --- TESTE 1: Grafo Completo K5 (Não direcionado) ---
  printf("\n--- Teste: Grafo Completo K5 ---\n");
  Graph* k5 = GraphCreate(5, 0, 0); // 5 vértices, não-direcionado
  for (unsigned int i = 0; i < 5; i++) {
    for (unsigned int j = i + 1; j < 5; j++) {
      GraphAddEdge(k5, i, j);
    }
  }
  GraphDisplayDOT(k5);
  GraphCheckInvariants(k5);

  // --- TESTE 2: Grafo Roda W6 (Direcionado) ---
  printf("\n--- Teste: Grafo Roda W6 (Vértice 0 é o centro) ---\n");
  Graph* w6 = GraphCreate(6, 0, 0); // 6 vértices, direcionado
  for (unsigned int i = 1; i <= 5; i++) {
    GraphAddEdge(w6, 0, i); // Centro para a periferia
    unsigned int next = (i % 5) + 1;
    GraphAddEdge(w6, i, next); // Ciclo exterior
  }
  GraphDisplayDOT(w6);
  
  // Testar pesos no Grafo Roda
  double* weights_w6 = GraphComputeVertexWeights(w6);
  printf("Peso do Vértice Central (0): %.2f (Esperado: 5.00)\n", weights_w6[0]);
  free(weights_w6);

  // --- TESTE 3: Grafo Desconexo (Dois triângulos isolados) ---
  printf("\n--- Teste: Grafo Desconexo (Dois Triângulos) ---\n");
  Graph* disconnected = GraphCreate(6, 0, 0);
  // Triângulo 1: 0-1-2
  GraphAddEdge(disconnected, 0, 1);
  GraphAddEdge(disconnected, 1, 2);
  GraphAddEdge(disconnected, 2, 0);
  // Triângulo 2: 3-4-5
  GraphAddEdge(disconnected, 3, 4);
  GraphAddEdge(disconnected, 4, 5);
  GraphAddEdge(disconnected, 5, 3);
  
  GraphDisplayDOT(disconnected);

  // --- LIMPEZA ---
  GraphDestroy(&k5);
  GraphDestroy(&w6);
  GraphDestroy(&disconnected);
}
