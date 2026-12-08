#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
};

struct Node* newnode(int value) {
    struct Node *temp = (struct Node*)malloc(sizeof(struct Node));
    temp->data = value;
    temp->left = temp->right = NULL;
    return temp;
}

struct Node* Insertnode(struct Node *node, int value) {
    if (node == NULL) {
        return newnode(value);
    }
    if (value < node->data) {
        node->left = Insertnode(node->left, value);
    } else if (value > node->data) {
        node->right = Insertnode(node->right, value);
    }
    return node;
}

void preorder(struct Node *root) {
    if (root != NULL) {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

void inorder(struct Node *root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

void postorder(struct Node *root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->data);
    }
}

int main() {
    struct Node *root = NULL;
    root = Insertnode(root, 50);
    Insertnode(root, 30);
    Insertnode(root, 60);
    Insertnode(root, 80);
    Insertnode(root, 40);
    Insertnode(root, 90);

    printf("Pre-order:\n");
    preorder(root);

    printf("\nPost-order:\n");
    postorder(root);

    printf("\nIn-order:\n");
    inorder(root);
    printf("\n");

    return 0;
}
