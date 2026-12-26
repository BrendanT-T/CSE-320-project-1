

#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H

typedef enum { WHITE, GRAY, BLACK } COLOR;

// A vertex of the graph. "key" doubles as Dijkstra's d[] value so the
// min-heap code can be generic over the key field.
typedef struct TAG_VERTEX {
    int    index;
    COLOR  color;
    double key;
    int    pi;        // predecessor index, 0 means nil
    int    position;  // position in the heap array (1-based), 0 if not in heap
} VERTEX;
typedef VERTEX *pVERTEX;

// A node on an adjacency list (one per directed edge).
typedef struct TAG_NODE {
    int  index;       // edge index from the input file
    int  u;
    int  v;
    double w;
    TAG_NODE *next;
} NODE;
typedef NODE *pNODE;

// Min-heap of pointers to vertices; H[1..size] is used.
typedef VERTEX ELEMENT;
typedef ELEMENT *pELEMENT;
typedef struct TAG_HEAP {
    int capacity;
    int size;
    pELEMENT *H;
} HEAP;
typedef HEAP *pHEAP;

// Stack of pointers to vertices.
typedef struct TAG_STACK {
    int capacity;
    int size;
    pVERTEX *S;
} STACK;
typedef STACK *pSTACK;

// The graph: V[1..n] vertices, ADJ[1..n] adjacency lists.
typedef struct TAG_GRAPH {
    int  n;
    int  m;
    bool directed;
    pVERTEX *V;
    pNODE   *ADJ;
} GRAPH;
typedef GRAPH *pGRAPH;

#endif
