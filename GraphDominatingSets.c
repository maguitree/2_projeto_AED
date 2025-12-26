//
// Algoritmos e Estruturas de Dados --- 2025/2026
//
// Joaquim Madeira - Nov 2025
//
// GraphDominatingSets - Computing Vertex Dominating Sets for UNDIRECTED graphs
//

// Student Name : Margarida Simões Pinheiro
// Student Number : 125011
// Student Name : Miguel Soares Sousa
// Student Number : 125624

/*** COMPLETE THE GraphIsDominatingSet FUNCTION ***/
/*** COMPLETE THE GraphMinDominatingSet FUNCTION ***/
/*** COMPLETE THE GraphMinWeightDominatingSet FUNCTION ***/

#include "GraphDominatingSets.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "Graph.h"
#include "IndicesSet.h"
#include "instrumentation.h"

//
// TO BE COMPLETED
//
// Check if the given set is a dominating set for the graph
// Return 1 if true, or 0 otherwise
//
// A dominating set is a set of graph vertices such that every other
// graph vertex not in the set is adjacent to a graph vertex in the set
//
int GraphIsDominatingSet(const Graph* g, IndicesSet* vertSet) {
  assert(g != NULL);
  assert(GraphIsDigraph(g) == 0);
  assert(IndicesSetIsEmpty(vertSet) == 0);

  IndicesSet* allVertices = GraphGetSetVertices(g);
  
  if (IndicesSetIsEmpty(allVertices)) {
      IndicesSetDestroy(&allVertices);
      return 1; 
  }

  int v = IndicesSetGetFirstElem(allVertices);

  while (v != -1) {
    if (IndicesSetContains(vertSet, v)) {
      v = IndicesSetGetNextElem(allVertices);
      continue; 
    }

    IndicesSet* neighbors = GraphGetSetAdjacentsTo(g, v);
    
    int coveredByNeighbor = 0;
    int neighbor = IndicesSetGetFirstElem(neighbors);
    
    while (neighbor != -1) {
      if (IndicesSetContains(vertSet, neighbor)) {
        coveredByNeighbor = 1;
        break; 
      }
      neighbor = IndicesSetGetNextElem(neighbors);
    }

    IndicesSetDestroy(&neighbors);

    if (!coveredByNeighbor) {
      IndicesSetDestroy(&allVertices);
      return 0; 
    }

    v = IndicesSetGetNextElem(allVertices);
  }

  IndicesSetDestroy(&allVertices);
  return 1; 
}

static void _minDomRecursive(const Graph* g, int* all_vertices_ids, int numVertices, 
                             int currentIdx, IndicesSet* currentSet, IndicesSet** bestSet) {

  // Count recursive calls
  InstrCount[0]++;
  
  if (IndicesSetGetNumElems(currentSet) >= IndicesSetGetNumElems(*bestSet)) {
    return;
  }

  if (currentIdx == numVertices) {
    
    if (IndicesSetIsEmpty(currentSet)) {
        return;
    }

    // Count set comparison
    InstrCount[1]++;
    if (GraphIsDominatingSet(g, currentSet)) {
      IndicesSetDestroy(bestSet);
      *bestSet = IndicesSetCreateCopy(currentSet);
    }
    return;
  }

  int vertexID = all_vertices_ids[currentIdx];

  IndicesSetAdd(currentSet, vertexID);
  _minDomRecursive(g, all_vertices_ids, numVertices, currentIdx + 1, currentSet, bestSet);

  IndicesSetRemove(currentSet, vertexID); 

  _minDomRecursive(g, all_vertices_ids, numVertices, currentIdx + 1, currentSet, bestSet);
}


IndicesSet* GraphComputeMinDominatingSet(const Graph* g) {
  assert(g != NULL);
  assert(GraphIsDigraph(g) == 0);

  unsigned int numVertices = GraphGetNumVertices(g);
  
  int* all_vertices_ids = (int*) malloc(numVertices * sizeof(int));
  if (all_vertices_ids == NULL) abort();
  
  IndicesSet* allVerticesSet = GraphGetSetVertices(g);
  int v = IndicesSetGetFirstElem(allVerticesSet);
  int i = 0;
  while(v != -1) {
    all_vertices_ids[i++] = v;
    v = IndicesSetGetNextElem(allVerticesSet);
  }
  
  IndicesSet* bestSet = IndicesSetCreateCopy(allVerticesSet); 
  IndicesSet* currentSet = IndicesSetCreateEmpty(GraphGetVertexRange(g));

  _minDomRecursive(g, all_vertices_ids, numVertices, 0, currentSet, &bestSet);

  free(all_vertices_ids);
  IndicesSetDestroy(&allVerticesSet);
  IndicesSetDestroy(&currentSet);

  return bestSet;
}

// Helper function
static void _minWeightDomRecursive(const Graph* g, int* all_vertices_ids, double* weightsArray, int numVertices, 
                                   int currentIdx, IndicesSet* currentSet, 
                                   double currentWeight, double* minWeight, 
                                   IndicesSet** bestSet) {
  
  // Count recursive calls
  InstrCount[0]++;

  // Discard if current weight is bigger or equal to the best weight
  if (currentWeight >= *minWeight) {
    return;
  }

  // Verify if all vertexes have been checked
  if (currentIdx == numVertices) {
    // Discard empty set
    if (IndicesSetIsEmpty(currentSet)) return;

    // Count set comparisons
    InstrCount[1]++;
    // If current set is dominating, it's the best one
    if (GraphIsDominatingSet(g, currentSet)) {
      *minWeight = currentWeight;
      IndicesSetDestroy(bestSet);
      *bestSet = IndicesSetCreateCopy(currentSet);
    }
    return;
  }

  int vID = all_vertices_ids[currentIdx];
  double vWeight = weightsArray[vID];

  // Call recursively (include current vertex)
  IndicesSetAdd(currentSet, vID);
  _minWeightDomRecursive(g, all_vertices_ids, weightsArray, numVertices, currentIdx + 1, 
                         currentSet, currentWeight + vWeight, minWeight, bestSet);

  // Call recursively (don't include current vertex)
  IndicesSetRemove(currentSet, vID);
  _minWeightDomRecursive(g, all_vertices_ids, weightsArray, numVertices, currentIdx + 1, 
                         currentSet, currentWeight, minWeight, bestSet);
}

//
// TO BE COMPLETED
//
// Compute a MIN WEIGHT VERTEX DOMINATING SET of the graph
// using an EXHAUSTIVE SEARCH approach
// Return the dominating set
//
IndicesSet* GraphComputeMinWeightDominatingSet(const Graph* g) {
  assert(g != NULL);
  assert(GraphIsDigraph(g) == 0);

  int numVertices = GraphGetNumVertices(g);
  int* all_vertices_ids = (int*)malloc(numVertices * sizeof(int));
  
  IndicesSet* allVerticesSet = GraphGetSetVertices(g);
  
  // Get array with weights
  double *weightsArray = GraphComputeVertexWeights(g);

  int v = IndicesSetGetFirstElem(allVerticesSet);
  double totalWeight = 0;
  int i = 0;
  
  // Calculate total weight
  while (v != -1) {
    all_vertices_ids[i++] = v;
    if (weightsArray[v] != -1.0) {
        totalWeight += weightsArray[v];
    }
    v = IndicesSetGetNextElem(allVerticesSet);
  }

  IndicesSet* bestSet = IndicesSetCreateCopy(allVerticesSet);
  double minWeight = totalWeight;
  IndicesSet* currentSet = IndicesSetCreateEmpty(GraphGetVertexRange(g));

  // Call the recursive search
  _minWeightDomRecursive(g, all_vertices_ids, weightsArray, numVertices, 0, currentSet, 0.0, &minWeight, &bestSet);

  // Clean up
  free(all_vertices_ids);
  free(weightsArray); 
  IndicesSetDestroy(&allVerticesSet);
  IndicesSetDestroy(&currentSet);

  return bestSet;
}

