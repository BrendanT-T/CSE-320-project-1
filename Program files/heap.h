

#ifndef HEAP_H
#define HEAP_H
#include "data_structures.h"

pHEAP    HeapInit(int capacity);
void     HeapReset(pHEAP pHeap);                 // empties the heap
void     HeapInsert(pHEAP pHeap, pELEMENT e);
pELEMENT HeapExtractMin(pHEAP pHeap);            // NULL if empty
void     HeapDecreaseKey(pHEAP pHeap, int position, double newKey);
void     HeapFree(pHEAP pHeap);

#endif
