
#include <cstdio>
#include <cstdlib>
#include "util.h"

static pNODE newNode(int index, int u, int v, double w) {
    pNODE p = (pNODE) calloc(1, sizeof(NODE));
    if (!p) { fprintf(stderr, "Error: out of memory (node).\n"); exit(1); }
    p->index = index; p->u = u; p->v = v; p->w = w; p->next = NULL;
    return p;
}

// Insert node at front or rear of ADJ[u]; tail[] tracks rear for O(1) append.
static void insertNode(pGRAPH g, pNODE *tail, int u, pNODE p, int flag) {
    if (flag == 1) {
        p->next = g->ADJ[u];
        g->ADJ[u] = p;
        if (tail[u] == NULL) tail[u] = p;
    } else {
        if (g->ADJ[u] == NULL) g->ADJ[u] = p;
        else tail[u]->next = p;
        tail[u] = p;
    }
}

pGRAPH ReadGraph(const char *fileName, bool directed, int flag) {
    FILE *fp = fopen(fileName, "r");
    if (!fp) {
        fprintf(stderr, "Error: cannot open input file %s.\n", fileName);
        return NULL;
    }
    int n, m;
    if (fscanf(fp, "%d %d", &n, &m) != 2 || n < 1 || m < 0) {
        fprintf(stderr, "Error: bad first line in input file.\n");
        fclose(fp);
        return NULL;
    }

    pGRAPH g = (pGRAPH) calloc(1, sizeof(GRAPH));
    g->n = n; g->m = m; g->directed = directed;
    g->V   = (pVERTEX *) calloc(n + 1, sizeof(pVERTEX));
    g->ADJ = (pNODE *)   calloc(n + 1, sizeof(pNODE));
    pNODE *tail = (pNODE *) calloc(n + 1, sizeof(pNODE));
    if (!g->V || !g->ADJ || !tail) {
        fprintf(stderr, "Error: out of memory (graph).\n");
        exit(1);
    }
    for (int i = 1; i <= n; i++) {
        g->V[i] = (pVERTEX) calloc(1, sizeof(VERTEX));
        g->V[i]->index = i;
    }

    for (int i = 0; i < m; i++) {
        int idx, u, v;
        double w;
        if (fscanf(fp, "%d %d %d %lf", &idx, &u, &v, &w) != 4) {
            fprintf(stderr, "Error: could not read edge %d of %d.\n", i + 1, m);
            break;
        }
        if (u < 1 || u > n || v < 1 || v > n) {
            fprintf(stderr, "Error: edge %d has out-of-range endpoint; skipped.\n", idx);
            continue;
        }
        insertNode(g, tail, u, newNode(idx, u, v, w), flag);
        if (!directed)
            insertNode(g, tail, v, newNode(idx, v, u, w), flag);
    }
    free(tail);
    fclose(fp);
    return g;
}

void PrintADJ(pGRAPH g) {
    for (int i = 1; i <= g->n; i++) {
        printf("ADJ[%d]:", i);
        for (pNODE p = g->ADJ[i]; p != NULL; p = p->next)
            printf("-->[%d %d: %4.2lf]", p->u, p->v, p->w);
        printf("\n");
    }
}

void FreeGraph(pGRAPH g) {
    if (!g) return;
    for (int i = 1; i <= g->n; i++) {
        pNODE p = g->ADJ[i];
        while (p) { pNODE nx = p->next; free(p); p = nx; }
        free(g->V[i]);
    }
    free(g->ADJ);
    free(g->V);
    free(g);
}
