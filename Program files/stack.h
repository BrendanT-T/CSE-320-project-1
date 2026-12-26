

#ifndef STACK_H
#define STACK_H
#include "data_structures.h"

pSTACK  StackInit(int capacity);
void    StackReset(pSTACK pStack);
void    StackPush(pSTACK pStack, pVERTEX v);
pVERTEX StackPop(pSTACK pStack);     // NULL if empty
bool    StackEmpty(pSTACK pStack);
void    StackFree(pSTACK pStack);

#endif
