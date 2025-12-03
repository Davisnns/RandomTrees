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

node_t createNode(int depth){
    node_t node;
    node.value = (float)rand() / (float)RAND_MAX; 
    node.depth = depth;
    node.filhos = (node_t*) 0;
    node.numFilhos = 0;
    return node;
}

void geraFilhos(node_t *node, int depth){
    if(node->value < 0.3){ //quantidade de filhos é dada em função do número aleatório armazenado em value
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
        node->filhos[i] = createNode(depth + 1);
        geraFilhos(&node->filhos[i], depth+1);
    }
}

void showTree(node_t node, int* count_ptr, int *maxDepth_ptr){
    printf("value: %f   depth: %i\n", node.value, node.depth);
    *count_ptr += 1;
    if(node.depth > *maxDepth_ptr) *maxDepth_ptr = node.depth;
    if(node.filhos == 0) return;
    for(int i = 0; i < node.numFilhos; i++){
        showTree(node.filhos[i], count_ptr, maxDepth_ptr);
    }
}

void freeTree(node_t *node){
    if(node == NULL) return;
    for (int i = 0; i < node->numFilhos; i++){
        freeTree(&node->filhos[i]);
    }
    free(node->filhos);
}

unsigned int getSeed(){
    struct timespec ts;
    timespec_get(&ts, TIME_UTC);
    return ts.tv_nsec ^ ts.tv_sec; 
}

int main(){    
    int *count_ptr, *maxDepth_ptr;
    maxDepth_ptr = (int*) calloc (1,sizeof(int));
    count_ptr = (int*) calloc (1,sizeof(int));
    
    srand(getSeed());
    node_t root = createNode(0);
    geraFilhos(&root, 0);
    showTree(root, count_ptr, maxDepth_ptr); 
    freeTree(&root);   
    
    printf("-------%i nodes---------\n", *count_ptr);
    printf("-----%i max depth-------\n\n", *maxDepth_ptr);
    free(count_ptr);
    free(maxDepth_ptr);
    return 0;
}