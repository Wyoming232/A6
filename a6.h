#include<stdlib.h>
#include<stdio.h>
#include<stdbool.h>
#include<string.h>
#include<string.h>
#include<math.h>

typedef struct Tnode{
    int x, y;
    int height;
    struct Tnode* left;
    struct Tnode* right;
} Tnode;

typedef struct{
    Tnode * root;
} AVL;

void freeTree(Tnode * root);
Tnode * createNode(int x, int y);
void addNode(Tnode ** root, Tnode * leaf);
int getBalance(Tnode * node);
int getHeight(Tnode * node);
void balance(Tnode ** node);
int checkAVL(Tnode * root, int x, int y, int r);
Tnode * rotate_l(Tnode * node);
Tnode * rotate_l_r(Tnode * node);
Tnode * rotate_r_l(Tnode * node);
Tnode * rotate_r(Tnode * node);