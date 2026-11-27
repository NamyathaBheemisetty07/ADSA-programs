#include <stdio.h>
#include <stdlib.h>

typedef enum { RED, BLACK } Color;

typedef struct Node {
    int data;
    Color color;
    struct Node *left, *right, *parent;
} Node;

/* Sentinel NIL node shared by the whole tree */
Node *NIL;
Node *root;

/* ---------- Helpers ---------- */

void initTree() {
    NIL = (Node *)malloc(sizeof(Node));
    NIL->color = BLACK;
    NIL->left = NIL->right = NIL->parent = NULL;
    NIL->data = 0;
    root = NIL;
}

Node *createNode(int data) {
    Node *n = (Node *)malloc(sizeof(Node));
    n->data = data;
    n->color = RED;              /* new nodes are always RED */
    n->left = n->right = n->parent = NIL;
    return n;
}

/* ---------- Rotations ---------- */

void leftRotate(Node *x) {
    Node *y = x->right;
    x->right = y->left;
    if (y->left != NIL)
        y->left->parent = x;
    y->parent = x->parent;
    if (x->parent == NIL)
        root = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;
    y->left = x;
    x->parent = y;
}

void rightRotate(Node *x) {
    Node *y = x->left;
    x->left = y->right;
    if (y->right != NIL)
        y->right->parent = x;
    y->parent = x->parent;
    if (x->parent == NIL)
        root = y;
    else if (x == x->parent->right)
        x->parent->right = y;
    else
        x->parent->left = y;
    y->right = x;
    x->parent = y;
}

/* ---------- Insertion ---------- */

void insertFixup(Node *z) {
    while (z->parent->color == RED) {
        if (z->parent == z->parent->parent->left) {
            Node *uncle = z->parent->parent->right;
            if (uncle->color == RED) {                 /* Case 1: recolor */
                z->parent->color = BLACK;
                uncle->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->right) {           /* Case 2: left rotate */
                    z = z->parent;
                    leftRotate(z);
                }
                z->parent->color = BLACK;              /* Case 3: right rotate */
                z->parent->parent->color = RED;
                rightRotate(z->parent->parent);
            }
        } else {                                       /* mirror image */
            Node *uncle = z->parent->parent->left;
            if (uncle->color == RED) {
                z->parent->color = BLACK;
                uncle->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->left) {
                    z = z->parent;
                    rightRotate(z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                leftRotate(z->parent->parent);
            }
        }
    }
    root->color = BLACK;
}

void insert(int data) {
    Node *z = createNode(data);
    Node *y = NIL;
    Node *x = root;

    while (x != NIL) {
        y = x;
        if (data == x->data) {          /* ignore duplicates */
            printf("Value %d already exists.\n", data);
            free(z);
            return;
        }
        x = (data < x->data) ? x->left : x->right;
    }

    z->parent = y;
    if (y == NIL)
        root = z;
    else if (data < y->data)
        y->left = z;
    else
        y->right = z;

    insertFixup(z);
}

/* ---------- Search ---------- */

Node *search(int key) {
    Node *cur = root;
    while (cur != NIL && cur->data != key)
        cur = (key < cur->data) ? cur->left : cur->right;
    return cur;
}

Node *minimum(Node *x) {
    while (x->left != NIL)
        x = x->left;
    return x;
}

/* ---------- Deletion ---------- */

void transplant(Node *u, Node *v) {
    if (u->parent == NIL)
        root = v;
    else if (u == u->parent->left)
        u->parent->left = v;
    else
        u->parent->right = v;
    v->parent = u->parent;
}

void deleteFixup(Node *x) {
    while (x != root && x->color == BLACK) {
        if (x == x->parent->left) {
            Node *w = x->parent->right;                /* sibling */
            if (w->color == RED) {                     /* Case 1 */
                w->color = BLACK;
                x->parent->color = RED;
                leftRotate(x->parent);
                w = x->parent->right;
            }
            if (w->left->color == BLACK && w->right->color == BLACK) {
                w->color = RED;                        /* Case 2 */
                x = x->parent;
            } else {
                if (w->right->color == BLACK) {        /* Case 3 */
                    w->left->color = BLACK;
                    w->color = RED;
                    rightRotate(w);
                    w = x->parent->right;
                }
                w->color = x->parent->color;           /* Case 4 */
                x->parent->color = BLACK;
                w->right->color = BLACK;
                leftRotate(x->parent);
                x = root;
            }
        } else {                                       /* mirror image */
            Node *w = x->parent->left;
            if (w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;
                rightRotate(x->parent);
                w = x->parent->left;
            }
            if (w->right->color == BLACK && w->left->color == BLACK) {
                w->color = RED;
                x = x->parent;
            } else {
                if (w->left->color == BLACK) {
                    w->right->color = BLACK;
                    w->color = RED;
                    leftRotate(w);
                    w = x->parent->left;
                }
                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->left->color = BLACK;
                rightRotate(x->parent);
                x = root;
            }
        }
    }
    x->color = BLACK;
}

void deleteNode(int key) {
    Node *z = search(key);
    if (z == NIL) {
        printf("Value %d not found.\n", key);
        return;
    }

    Node *y = z, *x;
    Color yOriginalColor = y->color;

    if (z->left == NIL) {
        x = z->right;
        transplant(z, z->right);
    } else if (z->right == NIL) {
        x = z->left;
        transplant(z, z->left);
    } else {
        y = minimum(z->right);                         /* inorder successor */
        yOriginalColor = y->color;
        x = y->right;
        if (y->parent == z) {
            x->parent = y;
        } else {
            transplant(y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }
        transplant(z, y);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }
    free(z);

    if (yOriginalColor == BLACK)
        deleteFixup(x);
}

/* ---------- Traversal / Display ---------- */

void inorder(Node *n) {
    if (n == NIL) return;
    inorder(n->left);
    printf("%d(%c) ", n->data, n->color == RED ? 'R' : 'B');
    inorder(n->right);
}

void printTree(Node *n, int space) {
    if (n == NIL) return;
    space += 6;
    printTree(n->right, space);
    printf("\n");
    for (int i = 6; i < space; i++) printf(" ");
    printf("%d(%c)\n", n->data, n->color == RED ? 'R' : 'B');
    printTree(n->left, space);
}

/* ---------- Main ---------- */

int main() {
    int choice, val;
    initTree();

    do {
        printf("\n===== RED-BLACK TREE MENU =====\n");
        printf("1. Insert\n2. Delete\n3. Search\n4. Inorder traversal\n");
        printf("5. Display tree (sideways)\n0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                scanf("%d", &val);
                insert(val);
                break;
            case 2:
                printf("Enter value to delete: ");
                scanf("%d", &val);
                deleteNode(val);
                break;
            case 3:
                printf("Enter value to search: ");
                scanf("%d", &val);
                if (search(val) != NIL)
                    printf("%d found in the tree.\n", val);
                else
                    printf("%d not found.\n", val);
                break;
            case 4:
                printf("Inorder: ");
                inorder(root);
                printf("\n");
                break;
            case 5:
                if (root == NIL) printf("Tree is empty.\n");
                else printTree(root, 0);
                break;
            case 0:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 0);

    return 0;
}
