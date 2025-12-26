#include <stdio.h>
#include <stdlib.h>
#include "Graph.h"
#include "GraphDominatingSets.h"
#include "instrumentation.h"

int main() {

    InstrName[0] = "chamadas_recursivas";
    InstrName[1] = "validacoes_dominio";

    InstrCalibrate(); 

    printf("--- Analise de Complexidade: Cardinalidade vs Peso ---\n");

    for (int n = 5; n <= 25; n++) {
        printf("\n>>> Grafo com %d vertices <<<\n", n);

       Graph* g = GraphCreate(n, 0, 1); 

        // Agora pode usar pesos nas arestas
        for (int i = 0; i < n; i++) {
            double pesoAresta = (double)((i % 5) + 1) * 10.0;
            GraphAddWeightedEdge(g, i, (i + 1) % n, pesoAresta);
        }

        // --- Teste: MinDominatingSet ---
        InstrReset(); 
        IndicesSet* ds = GraphComputeMinDominatingSet(g);
        printf("MinDominatingSet (Cardinalidade):");
        InstrPrint(); 
        IndicesSetDestroy(&ds);

        // --- Teste: MinWeightDominatingSet ---
        InstrReset(); 
        IndicesSet* wds = GraphComputeMinWeightDominatingSet(g);
        printf("MinWeightDominatingSet (Peso):");
        InstrPrint(); 
        IndicesSetDestroy(&wds);

        GraphDestroy(&g);
    }
    return 0;
}