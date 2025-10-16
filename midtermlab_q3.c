#include <stdio.h>
#define MAX_SIZE 100

struct Stack {
    int arr[MAX_SIZE];
    int top;
};

void initStack(struct Stack* s) {
    s->top = -1;
}
int isEmpty(struct Stack* s) {
    return s->top == -1;
}
int isFull(struct Stack* s) {
    return s->top == MAX_SIZE - 1;
}

void push(struct Stack* s, int op) {
    if (isFull(s)) {
        printf("Stack is full!\n");
        return;
    }
    s->arr[++s->top] = op;
}

// Pop operation from stack
int pop(struct Stack* s) {
    if (isEmpty(s)) {
        return -1; 
    }
    return s->arr[s->top--];
}

// new operation
void performOperation(struct Stack* undo, struct Stack* redo, int op) {
    push(undo, op);
    while (!isEmpty(redo)) {
        pop(redo);
    }
    printf("Performed operation: \"op%d\"\n", op);
}

// Undo operation
void undo(struct Stack* undo, struct Stack* redo) {
    if (isEmpty(undo)) {
        printf("No operation to be undone!\n");
        return;
    }
    int op = pop(undo);
    push(redo, op);

    if (!isEmpty(undo)) {
        int nextOp = undo->arr[undo->top];  
        printf("Undone. Next Operation that can be undone is \"op%d\"\n", nextOp);
    } else {
        printf("Undone. No more operations left to undo.\n");
    }
}

void redo(struct Stack* undo, struct Stack* redo) {
    if (isEmpty(redo)) {
        printf("No operation to redo!\n");
        return;
    }
    int op = pop(redo);
    push(undo, op);

    printf("Redo completed. Next Operation that can be undone is \"op%d\"\n", op);
}

int main() {
    struct Stack undoStack, redoStack;
    initStack(&undoStack);
    initStack(&redoStack);

    performOperation(&undoStack, &redoStack, 1);
    performOperation(&undoStack, &redoStack, 2);
    performOperation(&undoStack, &redoStack, 3);
    undo(&undoStack, &redoStack);
    redo(&undoStack, &redoStack);
    performOperation(&undoStack, &redoStack, 4);
    undo(&undoStack, &redoStack);

    return 0;
}
