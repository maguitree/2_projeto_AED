#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "Graph.h"
#include "GraphDominatingSets.h"

int main() {
    srand(time(NULL)); 

    printf("Vertices;TempoNormal(s);TempoPesos(s)\n");
    
    for (int n = 5; n <= 25; n++) {
        
        Graph* g = GraphCreate(n, 0, 0); 
        
        for(int i=0; i<n; i++) {
            for(int j=i+1; j<n; j++) {
                if ((rand() % 100) < 30) GraphAddEdge(g, i, j);
            }
        }

        // Medir Tempo 1 (Normal)
        clock_t inicio = clock();
        IndicesSet* result1 = GraphComputeMinDominatingSet(g);
        clock_t fim = clock();
        double tempo_normal = (double)(fim - inicio) / CLOCKS_PER_SEC;

        // Medir Tempo 2 (Pesos)
        inicio = clock();
        IndicesSet* result2 = GraphComputeMinWeightDominatingSet(g);
        fim = clock();
        double tempo_pesos = (double)(fim - inicio) / CLOCKS_PER_SEC;

        printf("%d;%f;%f\n", n, tempo_normal, tempo_pesos);

        IndicesSetDestroy(&result1);
        IndicesSetDestroy(&result2);
        GraphDestroy(&g);
    }
    return 0;
}