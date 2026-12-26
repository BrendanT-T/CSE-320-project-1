
#include "main.h"

static bool inRange(pGRAPH g, int x) { return x >= 1 && x <= g->n; }

int main(int argc, char *argv[]) {
    // ---- validate execution ----
    bool ok = (argc == 4);
    bool directed = false;
    int flag = 0;
    if (ok) {
        if      (strcmp(argv[2], "DirectedGraph") == 0)   directed = true;
        else if (strcmp(argv[2], "UndirectedGraph") == 0) directed = false;
        else ok = false;
        if      (strcmp(argv[3], "1") == 0) flag = 1;
        else if (strcmp(argv[3], "2") == 0) flag = 2;
        else ok = false;
    }
    if (!ok) {
        fprintf(stderr, "Usage: ./PJ3 <InputFile> <GraphType> <Flag>\n");
        return 1;
    }

    // ---- build graph, heap, stack ----
    pGRAPH g = ReadGraph(argv[1], directed, flag);
    if (!g) return 1;
    pHEAP  pHeap  = HeapInit(g->n);
    pSTACK pStack = StackInit(g->n);

    LAST_COMPUTATION last = NO_COMPUTATION;
    int lastSource = 0, lastDest = 0;

    // ---- instruction loop ----
    char line[MAX_LINE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char cmd[MAX_LINE];
        int a, b;
        int cnt = sscanf(line, "%s", cmd);
        if (cnt != 1) continue;                  // blank line

        if (strcmp(cmd, "Stop") == 0) {
            break;
        } else if (strcmp(cmd, "PrintADJ") == 0) {
            PrintADJ(g);
        } else if (strcmp(cmd, "SinglePair") == 0) {
            if (sscanf(line, "%*s %d %d", &a, &b) == 2 && inRange(g, a) && inRange(g, b)) {
                Dijkstra(g, pHeap, a, b);
                last = PAIR; lastSource = a; lastDest = b;
            } else {
                fprintf(stderr, "Error: Invalid instruction.\n");
            }
        } else if (strcmp(cmd, "SingleSource") == 0) {
            if (sscanf(line, "%*s %d", &a) == 1 && inRange(g, a)) {
                Dijkstra(g, pHeap, a, 0);
                last = SOURCE; lastSource = a; lastDest = 0;
            } else {
                fprintf(stderr, "Error: Invalid instruction.\n");
            }
        } else if (strcmp(cmd, "PrintLength") == 0 || strcmp(cmd, "PrintPath") == 0) {
            bool isLength = (strcmp(cmd, "PrintLength") == 0);
            bool valid = sscanf(line, "%*s %d %d", &a, &b) == 2
                         && inRange(g, a) && inRange(g, b)
                         && last != NO_COMPUTATION
                         && a == lastSource
                         && (last == SOURCE || b == lastDest);
            if (!valid) {
                fprintf(stderr, "Error: Invalid instruction.\n");
            } else if (isLength) {
                PrintLength(g, a, b);
            } else {
                PrintPath(g, pStack, a, b);
            }
        } else {
            fprintf(stderr, "Error: Invalid instruction.\n");
        }
    }

    // ---- release memory ----
    HeapFree(pHeap);
    StackFree(pStack);
    FreeGraph(g);
    return 0;
}
