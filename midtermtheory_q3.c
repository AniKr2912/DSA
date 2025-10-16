#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// part a

struct Node {
    char ch;
    int freq;
    struct Node* left;
    struct Node* right;
};

struct Queue {
    struct Node* arr[MAX_SIZE];
    int front, rear;
};

void initQueue(struct Queue* q) { q->front = -1; q->rear = -1; }
int isEmpty(struct Queue* q) { return q->front == -1 || q->front > q->rear; }
void enqueue(struct Queue* q, struct Node* node) {
    if(q->rear == MAX_SIZE - 1) return;
    if(q->front == -1) q->front = 0;
    q->arr[++q->rear] = node;
}
struct Node* dequeue(struct Queue* q) { return isEmpty(q) ? NULL : q->arr[q->front++]; }

struct Node* createNode(char ch) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->ch = ch;
    node->freq = 1;
    node->left = node->right = NULL;
    return node;
}

struct Node* buildTree(char* str) {
    if(!str || str[0] == '\0') return NULL;

    struct Node* root = createNode(str[0]);
    struct Queue q;
    initQueue(&q);
    enqueue(&q, root);

    for(int i=1; str[i] != '\0'; i++) {
        int found = 0;

        // BFS to check for duplicate
        struct Queue tempQ;
        initQueue(&tempQ);
        enqueue(&tempQ, root);
        while(!isEmpty(&tempQ)) {
            struct Node* curr = dequeue(&tempQ);
            if(curr->ch == str[i]) {
                curr->freq++;
                found = 1;
                break;
            }
            if(curr->left) enqueue(&tempQ, curr->left);
            if(curr->right) enqueue(&tempQ, curr->right);
        }

        if(!found) {
            while(!isEmpty(&q)) {
                struct Node* curr = dequeue(&q);
                if(!curr->left) { curr->left = createNode(str[i]); enqueue(&q, curr->left); break; }
                else enqueue(&q, curr->left);
                if(!curr->right) { curr->right = createNode(str[i]); enqueue(&q, curr->right); break; }
                else enqueue(&q, curr->right);
            }
        }
    }

    return root;
}

//part b
void levelOrderTraversal(struct Node* root) {
    if(!root) return;
    struct Queue q;
    initQueue(&q);
    enqueue(&q, root);
    while(!isEmpty(&q)) {
        struct Node* curr = dequeue(&q);
        printf("(%c, %d) ", curr->ch, curr->freq);
        if(curr->left) enqueue(&q, curr->left);
        if(curr->right) enqueue(&q, curr->right);
    }
    printf("\n");
}

int main() {
    char str[] = "programming";
    struct Node* root = buildTree(str);
    printf("Level-order traversal: ");
    levelOrderTraversal(root);
    return 0;
}
