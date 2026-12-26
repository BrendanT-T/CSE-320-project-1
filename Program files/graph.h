

#ifndef GRAPH_H
#define GRAPH_H
#include "data_structures.h"

// Dijkstra from source s. If dest > 0, stops as soon as dest is finalized
// (SinglePair); if dest == 0, computes all shortest paths (SingleSource).
void Dijkstra(pGRAPH g, pHEAP pHeap, int s, int dest);

// Both print "There is no path from s to t." when t is unreachable.
void PrintLength(pGRAPH g, int s, int t);
void PrintPath(pGRAPH g, pSTACK pStack, int s, int t);

#endif
 