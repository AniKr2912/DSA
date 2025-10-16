#include <stdio.h>
#include <stdlib.h>

struct Node {
    int songID;
    struct Node* next;
};

// Reversing a segment of the playlist from m to n
struct Node* reversePlaylistSegment(struct Node* head, int m, int n) {
    if (head == NULL || m >= n) return head;

  
    struct Node* prev = NULL;
    struct Node* current = head;
    int count = 1;

    while (current != NULL && count < m) {
        prev = current;
        current = current->next;
        count++;
    }

    if (current == NULL) return head;
    struct Node* start = current;
    struct Node* prevSeg = prev;

    // Reverse the segment from m to n
    struct Node* next = NULL;
    int segCount = 0;
    while (current != NULL && segCount < (n - m + 1)) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
        segCount++;
    }
    if (prevSeg != NULL) {
        prevSeg->next = prev;
    } else {
        head = prev;
    }
    start->next = current;

    return head;
}

// Function to create a new node
struct Node* createNode(int songID) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->songID = songID;
    newNode->next = NULL;
    return newNode;
}

// print the playlist
void printPlaylist(struct Node* head) {
    struct Node* temp = head;
    while (temp != NULL) {
        printf("%d", temp->songID);
        if (temp->next != NULL) printf(" > ");
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    // Create a sample playlist: 101 > 102 > 103 > 104 > 105 > 106 > 107
    struct Node* head = createNode(101);
    head->next = createNode(102);
    head->next->next = createNode(103);
    head->next->next->next = createNode(104);
    head->next->next->next->next = createNode(105);
    head->next->next->next->next->next = createNode(106);
    head->next->next->next->next->next->next = createNode(107);

    int m = 2, n = 5;

    printf("Original playlist: ");
    printPlaylist(head);

    head = reversePlaylistSegment(head, m, n);

    printf("Modified playlist: ");
    printPlaylist(head);

    return 0;
}