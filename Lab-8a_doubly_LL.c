#include <stdio.h>
#include <stdlib.h>

struct Node {
    struct Node *prev;
    struct Node *next;
    int data;
};

struct Node *head = NULL;

struct Node* createNode(int val) {
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = val;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

void insertEnd(int val) {
    struct Node *newNode = createNode(val);
    if (head == NULL) {
        head = newNode;
        return;
    }
    struct Node *curr = head;
    while (curr->next != NULL) {
        curr = curr->next;
    }
    curr->next = newNode;
    newNode->prev = curr;
}

void insertLeft(int target, int newVal) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    struct Node *curr = head;
    while (curr != NULL && curr->data != target) {
        curr = curr->next;
    }

    if (curr == NULL) {
        printf("Target %d not found in the list.\n", target);
        return;
    }

    struct Node *newNode = createNode(newVal);
    newNode->next = curr;
    newNode->prev = curr->prev;

    if (curr->prev != NULL) {
        curr->prev->next = newNode;
    } else {
        head = newNode;
    }
    curr->prev = newNode;
    printf("Inserted %d to the left of %d.\n", newVal, target);
}

void deleteNodeAtValue(int target) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    struct Node *curr = head;
    while (curr != NULL && curr->data != target) {
        curr = curr->next;
    }

    if (curr == NULL) {
        printf("Value %d not found in the list.\n", target);
        return;
    }

    if (curr == head) {
        head = curr->next;
    }

    if (curr->next != NULL) {
        curr->next->prev = curr->prev;
    }

    if (curr->prev != NULL) {
        curr->prev->next = curr->next;
    }

    free(curr);
    printf("Deleted node with value %d.\n", target);
}

void display() {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    struct Node *curr = head;
    printf("List: NULL <-> ");
    while (curr != NULL) {
        printf("%d <-> ", curr->data);
        curr = curr->next;
    }
    printf("NULL\n");
}

int main() {
    insertEnd(10);
    insertEnd(20);
    insertEnd(30);
    display();

    insertLeft(20, 15);
    display();

    insertLeft(10, 5);
    display();

    deleteNodeAtValue(20);
    display();

    deleteNodeAtValue(5);
    display();

    deleteNodeAtValue(30);
    display();

    return 0;
}
