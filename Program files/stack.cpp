

#include <cstdio>
#include <cstdlib>
#include "stack.h"

pSTACK StackInit(int capacity) {
    pSTACK s = (pSTACK) calloc(1, sizeof(STACK));
    if (!s) { fprintf(stderr, "Error: out of memory (stack).\n"); exit(1); }
    s->capacity = capacity;
    s->size = 0;
    s->S = (pVERTEX *) calloc(capacity + 1, sizeof(pVERTEX));
    if (!s->S) { fprintf(stderr, "Error: out of memory (stack array).\n"); exit(1); }
    return s;
}

void StackReset(pSTACK s) {
    if (s) s->size = 0;
}

void StackPush(pSTACK s, pVERTEX v) {
    if (s->size >= s->capacity) {
        fprintf(stderr, "Error: stack overflow.\n");
        return;
    }
    s->S[++s->size] = v;
}

pVERTEX StackPop(pSTACK s) {
    if (s->size < 1) return NULL;
    return s->S[s->size--];
}

bool StackEmpty(pSTACK s) {
    return s->size == 0;
}

void StackFree(pSTACK s) {
    if (!s) return;
    free(s->S);
    free(s);
}
