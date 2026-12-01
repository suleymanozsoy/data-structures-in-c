#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct Node
{

    int data;
    int height;
    struct Node *left;
    struct Node *right;

} Node;

int height(Node *p);

void update_height(Node *p);

Node *create_node(int data)
{

    Node *p = malloc(sizeof(Node));

    if (p == NULL)
        return NULL;

    p->data = data;
    p->height = 0;
    p->left = NULL;
    p->right = NULL;

    return p;
}

Node *rotate_right(Node *p)
{

    Node *q = p->left;

    Node *temp = q->right;

    q->right = p;

    p->left = temp;

    update_height(p);
    update_height(q);

    return q;
}

Node *rotate_left(Node *p)
{

    Node *q = p->right;

    Node *temp = q->left;

    q->left = p;

    p->right = temp;

    update_height(p);
    update_height(q);

    return q;
}

int height(Node *p)
{

    if (p == NULL)
        return -1;

    return p->height;
}

int max(int a, int b)
{

    return a > b ? a : b;
}

void update_height(Node *p)
{

    if (p == NULL)
        return;

    p->height = 1 + max(height(p->left), height(p->right));
}

int balance_factor(Node *p)
{

    if (p == NULL)
        return 0;

    return (height(p->left) - height(p->right));
}

Node *insert(Node *p, int value)
{

    if (p == NULL)
        return create_node(value);

    if (value == p->data)
        return p;

    if (value < p->data)
        p->left = insert(p->left, value);

    else
        p->right = insert(p->right, value);

    update_height(p);

    int balance = balance_factor(p);
    // L/L Rotation
    if (balance > 1 && value < p->left->data)
        return rotate_right(p);
    // R/R Rotation
    if (balance < -1 && value > p->right->data)
        return rotate_left(p);
    // L/R Rotation
    if (balance > 1 && value > p->left->data)
    {
        p->left = rotate_left(p->left);
        return rotate_right(p);
    }
    // R/L Rotation
    if (balance < -1 && value < p->right->data)
    {
        p->right = rotate_right(p->right);
        return rotate_left(p);
    }

    return p;
}

void free_tree(Node *p)
{
    if (p == NULL)
        return;

    free_tree(p->left);
    free_tree(p->right);

    free(p);
}

int main(void)
{

    Node *root = NULL;

    root = insert(root, 30);
    root = insert(root, 20);
    root = insert(root, 10);

    printf("Root: %d\n", root->data);
    printf("Left: %d\n", root->left->data);
    printf("Right: %d\n", root->right->data);

    return 0;
}