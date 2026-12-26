// Name: YOUR NAME HERE
// ASU ID: YOUR ASU ID HERE

#include <cstdio>
#include <cfloat>
#include "graph.h"
#include "heap.h"
#include "stack.h"

void Dijkstra(pGRAPH g, pHEAP pHeap, int s, int dest) {
    // Initialize single source
    for (int i = 1; i <= g->n; i++) {
        g->V[i]->key = DBL_MAX;
        g->V[i]->pi = 0;
        g->V[i]->color = WHITE;
        g->V[i]->position = 0;
    }
    g->V[s]->key = 0.0;

    HeapReset(pHeap);
    for (int i = 1; i <= g->n; i++) {
        HeapInsert(pHeap, g->V[i]);
        g->V[i]->color = GRAY;
    }

    while (pHeap->size > 0) {
        pVERTEX u = HeapExtractMin(pHeap);
        if (u->key == DBL_MAX) break;      // remaining vertices unreachable
        u->color = BLACK;
        if (dest > 0 && u->index == dest) break;

        for (pNODE e = g->ADJ[u->index]; e != NULL; e = e->next) {
            pVERTEX v = g->V[e->v];
            if (v->color == BLACK) continue;
            double nd = u->key + e->w;
            if (nd < v->key) {
                v->pi = u->index;
                HeapDecreaseKey(pHeap, v->position, nd);
            }
        }
    }
}

void PrintLength(pGRAPH g, int s, int t) {
    if (g->V[t]->key == DBL_MAX)
        printf("There is no path from %d to %d.\n", s, t);
    else
        printf("The length of the shortest path from %d to %d is: %8.2lf\n",
               s, t, g->V[t]->key);
}

void PrintPath(pGRAPH g, pSTACK pStack, int s, int t) {
    if (g->V[t]->key == DBL_MAX) {
        printf("There is no path from %d to %d.\n", s, t);
        return;
    }
    // Trace predecessors from t back to s, then pop to get forward order.
    StackReset(pStack);
    int cur = t;
    while (cur != 0) {
        StackPush(pStack, g->V[cur]);
        if (cur == s) break;
        cur = g->V[cur]->pi;
    }
    printf("The shortest path from %d to %d is:\n", s, t);
    bool first = true;
    while (!StackEmpty(pStack)) {
        pVERTEX v = StackPop(pStack);
        if (!first) printf("-->");
        printf("[%d:%8.2lf]", v->index, v->key);
        first = false;
    }
    printf(".\n");
}