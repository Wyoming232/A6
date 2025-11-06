#include"a6.h"

int main(int argc, char ** argv) {
    if(argc != 2) {
        perror("Not enough arguments");
        return EXIT_FAILURE;
    }
    FILE * fptr = fopen(argv[1], "r");
    if(fptr == NULL) perror("Failed to open file");

    int x, y;
    char buffer [50];

    AVL * points = malloc(sizeof(AVL));
    points->root = NULL;

    while(fgets(buffer, 50, fptr) != NULL) {
        sscanf(buffer, "%d %d\n", &x, &y);

        Tnode * newNode = createNode(x, y);

        addNode(&(points->root), newNode);
    }

    int r;
    printf("> ");
    while(fscanf(stdin, "%d %d %d", &x, &y, &r) == 3) {
        printf("%d\n", checkAVL(points->root, x, y, r));
        printf("> ");
    }

    freeTree(points->root);
    free(points);
    fclose(fptr);

    return EXIT_SUCCESS;
}

void freeTree(Tnode * root) {
    if(root == NULL) return;

    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

Tnode * createNode(int x, int y) {
    Tnode * newNode = malloc(sizeof(Tnode));

    newNode->x = x;
    newNode->y = y;
    newNode->height = 0;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

void addNode(Tnode ** root, Tnode * leaf) {
    // recursive if-else statement block to traverse and insert the node in the appropriate place in the tree
    if((*root)== NULL) {
        *root = leaf;
        return;
    }
    else if(leaf->x > (*root)->x) addNode(&(*root)->right, leaf);
    else addNode(&(*root)->left, leaf);

    // if we have found the correct spot to add the node, we return and move on to calculating height of the node
    (*root)->height = fmax(getHeight((*root)->left), getHeight((*root)->right)) + 1;

    // after recalculating height of the node, we check if its balance factor is greater than 2 or less than -2
    // if so, we balance the node
    balance(root);
}

void balance(Tnode ** node) {
    int root_bal = getBalance(*node);

    if(root_bal < 2 && root_bal > -2) return;
    else if(root_bal == 2) {
        if(getBalance((*node)->left) >= 0) *node = rotate_r(*node);
        else *node = rotate_l_r(*node);
    } else if(root_bal == -2) {
        if(getBalance((*node)->right) >= 0) *node = rotate_r_l(*node);
        else *node = rotate_l(*node);
    }
}

int getHeight(Tnode * node) {
    if(node == NULL) return -1;
    else return node->height;
}

int getBalance(Tnode * node) {
    return getHeight(node->left) - getHeight(node->right);
}

Tnode * rotate_r(Tnode * node) {
    Tnode * root = node->left;
    node->left = root->right;
    root->right = node;

    node->height = fmax(getHeight(node->left), getHeight(node->right)) + 1;
    root->height = fmax(getHeight(root->left), getHeight(root->right)) + 1;

    return root;
}

Tnode * rotate_l_r(Tnode * node) {
    Tnode * root = node->left->right;

    node->left->right = root->left;
    root->left = node->left;
    node->left = root->right;
    root->right = node;

    root->left->height = fmax(getHeight(root->left->left), getHeight(root->left->right)) + 1;
    root->right->height = fmax(getHeight(root->right->left), getHeight(root->right->right)) + 1;
    root->height = fmax(getHeight(root->left), getHeight(root->right)) + 1;

    return root;
}

Tnode * rotate_r_l(Tnode * node) {
    Tnode * root = node->right->left;

    node->right->left = root->right;
    root->right = node->right;
    node->right = root->left;
    root->left = node;

    root->left->height = fmax(getHeight(root->left->left), getHeight(root->left->right)) + 1;
    root->right->height = fmax(getHeight(root->right->left), getHeight(root->right->right)) + 1;
    root->height = fmax(getHeight(root->left), getHeight(root->right)) + 1;

    return root;
}

Tnode * rotate_l(Tnode * node) {
    Tnode * root = node->right;

    node->right = root->left;
    root->left = node;

    node->height = fmax(getHeight(node->left), getHeight(node->right)) + 1;
    root->height = fmax(getHeight(root->left), getHeight(root->right)) + 1;

    return root;
}

int checkAVL(Tnode * root, int x, int y, int r) {
    if(root == NULL) return 0;

    long long dx = (long long)root->x - x;
    long long dy = (long long)root->y - y;
    long long r_sq = (long long)r * r;
    if(root->x <= x + r && root->x >= x - r) {
        if((dx*dx) + (dy*dy) <= r_sq) return (1 + checkAVL(root->right, x, y, r) + checkAVL(root->left, x, y, r));
        else return (checkAVL(root->right, x, y, r) + checkAVL(root->left, x, y, r));
    } 
    else if(root->x > x + r) return checkAVL(root->left, x, y, r);
    else if(root->x < x - r) return checkAVL(root->right, x, y, r);
    else return 0;
}