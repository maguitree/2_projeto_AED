#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include "Graph.h"
#include "GraphDominatingSets.h"

int main() {
    printf("Vertices;Tempo(s)\n");
    
    for (int n = 5; n <= 25; n++) {
        
        Graph* g = GraphCreate(n, 0, 0); 
        
        for(int i=0; i<n; i++) {
            for(int j=i+1; j<n; j++) {
                if ((rand() % 100) < 30) GraphAddEdge(g, i, j);
            }
        }

        clock_t inicio = clock();
        
        IndicesSet* result = GraphComputeMinDominatingSet(g);
        
        clock_t fim = clock();
        double tempo_gasto = (double)(fim - inicio) / CLOCKS_PER_SEC;

        printf("%d;%f\n", n, tempo_gasto);

        IndicesSetDestroy(&result);
        GraphDestroy(&g);
    }
    return 0;
}