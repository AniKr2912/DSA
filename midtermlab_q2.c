#include <stdio.h>
#define MAX_SIZE 4 // queue can hold 4 calls

struct Queue {
    int arr[MAX_SIZE];
    int front, rear;
    int count;
};

void initQueue(struct Queue* q) {
    q->front = 0;
    q->rear = -1;
    q->count = 0;
}

int isFull(struct Queue* q) {
    return q->count == MAX_SIZE;
}

int isEmpty(struct Queue* q) {
    return q->count == 0;
}

void enqueue(struct Queue* q, int customerID) {
    if (isFull(q)) {
        printf("Queue is full! Please wait.\n");
        return;
    }
    q->rear = (q->rear + 1) % MAX_SIZE;
    q->arr[q->rear] = customerID;
    q->count++;
    printf("Call added: %d\n", customerID);
}

int dequeue(struct Queue* q) {
    if (isEmpty(q)) {
        printf("Queue is empty!\n");
        return -1;
    }
    int customerID = q->arr[q->front];
    q->front = (q->front + 1) % MAX_SIZE;
    q->count--;
    printf("Removed customer: %d\n", customerID);
    return customerID;
}

void printQueue(struct Queue* q) {
    if (isEmpty(q)) {
        printf("Queue is empty!\n");
        return;
    }
    printf("Customers in queue: ");
    int i = q->front;
    for (int c = 0; c < q->count; c++) {
        printf("%d", q->arr[i]);
        if (c < q->count - 1) printf(" ");
        i = (i + 1) % MAX_SIZE;
    }
    printf("\n");
}

int main() {
    struct Queue q;
    initQueue(&q);

    // Add calls
    enqueue(&q, 101);
    enqueue(&q, 102);
    enqueue(&q, 103);
    enqueue(&q, 104);
    printQueue(&q);

    // extra added 
    enqueue(&q, 105);

    // Remove one call
    dequeue(&q);
    printQueue(&q);

    // Add more calls
    enqueue(&q, 105);
    printQueue(&q);

    // Remove two calls
    dequeue(&q);
    dequeue(&q);
    printQueue(&q);

    // Add remaining calls
    enqueue(&q, 106);
    enqueue(&q, 107);
    printQueue(&q);

    return 0;
}
