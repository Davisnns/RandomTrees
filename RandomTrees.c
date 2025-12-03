#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct n
{
    float value;
    int depth;
    int numFilhos;
    struct n *filhos;
} node_t;

node_t criaNode(int depth){
    node_t node;
    node.value = (float)rand() / (float)RAND_MAX; 
    node.depth = depth;
    node.filhos = (node_t*) 0;
    node.numFilhos = 0;
    return node;
}

void geraFilhos(node_t *node, int depth){
    if(node->value < 0.3){
        node->numFilhos = 0;
        return;
    } 
    else{
        if ( node->value < 0.8) node->numFilhos = 1;
        else {
            if(node->value < 0.93) node->numFilhos = 2;
            else {
                if (node->value < 0.97) node->numFilhos = 3;
                else node->numFilhos = 4;
            }
        }
    }
    
    node->filhos = (node_t*) malloc (sizeof(node_t) * node->numFilhos);
    for(int i = 0; i < node->numFilhos; i++){
        node->filhos[i] = criaNode(depth + 1);
        geraFilhos(&node->filhos[i], depth+1);
    }
}

void showTree(node_t node, int* count_ptr, int *maxDepth){
    printf("value: %f   depth: %i\n", node.value, node.depth);
    *count_ptr += 1;
    if(node.depth > *maxDepth) *maxDepth = node.depth;
    if(node.filhos == 0) return;
    for(int i = 0; i < node.numFilhos; i++){
        showTree(node.filhos[i], count_ptr, maxDepth);
    }
}

int main(){
    struct timespec ts;
    node_t raiz;
    int *count_ptr, *maxDepth;
    maxDepth = (int*) malloc (sizeof(int));
    count_ptr = (int*) malloc (sizeof(int));
    *count_ptr = 0;
    *maxDepth = 0;

    timespec_get(&ts, TIME_UTC);
    unsigned int seed = ts.tv_nsec ^ ts.tv_sec; // Mistura segundos e nanossegundos 
    srand(seed);
    raiz = criaNode(0);

    geraFilhos(&raiz, 0);
    showTree(raiz, count_ptr, maxDepth); 
    printf("-------%i nodes---------\n", *count_ptr);
    printf("-----%i max depth-------\n\n", *maxDepth);

    return 0;
}