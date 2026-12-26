

#include <cstdio>
#include <cstdlib>
#include "heap.h"

static void swapElems(pHEAP h, int i, int j) {
    pELEMENT t = h->H[i];
    h->H[i] = h->H[j];
    h->H[j] = t;
    h->H[i]->position = i;
    h->H[j]->position = j;
}

static void siftUp(pHEAP h, int i) {
    while (i > 1 && h->H[i]->key < h->H[i / 2]->key) {
        swapElems(h, i, i / 2);
        i /= 2;
    }
}

static void minHeapify(pHEAP h, int i) {
    while (true) {
        int l = 2 * i, r = 2 * i + 1, smallest = i;
        if (l <= h->size && h->H[l]->key < h->H[smallest]->key) smallest = l;
        if (r <= h->size && h->H[r]->key < h->H[smallest]->key) smallest = r;
        if (smallest == i) break;
        swapElems(h, i, smallest);
        i = smallest;
    }
}

pHEAP HeapInit(int capacity) {
    pHEAP h = (pHEAP) calloc(1, sizeof(HEAP));
    if (!h) { fprintf(stderr, "Error: out of memory (heap).\n"); exit(1); }
    h->capacity = capacity;
    h->size = 0;
    h->H = (pELEMENT *) calloc(capacity + 1, sizeof(pELEMENT));
    if (!h->H) { fprintf(stderr, "Error: out of memory (heap array).\n"); exit(1); }
    return h;
}

void HeapReset(pHEAP h) {
    if (h) h->size = 0;
}

void HeapInsert(pHEAP h, pELEMENT e) {
    if (h->size >= h->capacity) {
        fprintf(stderr, "Error: heap is full.\n");
        return;
    }
    h->size++;
    h->H[h->size] = e;
    e->position = h->size;
    siftUp(h, h->size);
}

pELEMENT HeapExtractMin(pHEAP h) {
    if (h->size < 1) return NULL;
    pELEMENT min = h->H[1];
    h->H[1] = h->H[h->size];
    h->H[1]->position = 1;
    h->size--;
    min->position = 0;
    if (h->size > 1) minHeapify(h, 1);
    return min;
}

void HeapDecreaseKey(pHEAP h, int position, double newKey) {
    if (position < 1 || position > h->size) {
        fprintf(stderr, "Error: invalid heap position in DecreaseKey.\n");
        return;
    }
    if (newKey > h->H[position]->key) {
        fprintf(stderr, "Error: new key is larger than current key.\n");
        return;
    }
    h->H[position]->key = newKey;
    siftUp(h, position);
}

void HeapFree(pHEAP h) {
    if (!h) return;
    free(h->H);
    free(h);
}
