

#ifndef UTIL_H
#define UTIL_H
#include "data_structures.h"

// Reads the graph from fileName and builds adjacency lists.
// flag 1: insert at front of lists; flag 2: insert at rear.
// Returns NULL (after writing a message to stderr) on failure.
pGRAPH ReadGraph(const char *fileName, bool directed, int flag);

void PrintADJ(pGRAPH g);
void FreeGraph(pGRAPH g);

#endif
