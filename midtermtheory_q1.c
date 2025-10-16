#include <stdio.h>
#include <string.h>

#define DAYS 30
#define MAX_MEMBERS 100

//Structure to store members data
struct Member {
    char name[50];
    int steps[DAYS];
};

// function seeing step counts
void analyzeSteps(struct Member members[], int n) {
    for (int i = 0; i < n; i++) {
        int count = 0;
        int max_steps = members[i].steps[0];

        // Calculate number of days greater than 10000 and find maximum
        for (int j = 0; j < DAYS; j++) {
            if (members[i].steps[j] > 10000)
                count++;
            if (members[i].steps[j] > max_steps)
                max_steps = members[i].steps[j];
        }

        // result
        printf("\nMember: %s\n", members[i].name);
        printf("Number of days exceeded 10,000 steps: %d\n", count);
        printf("Maximum step count: %d\n", max_steps);
    }
}

int main() {
    int n;

    printf("Enter number of members: ");
    scanf("%d", &n);

    struct Member members[MAX_MEMBERS];

    // Input data for each member
    for (int i = 0; i < n; i++) {
        printf("\nEnter name of member %d: ", i + 1);
        scanf("%s", members[i].name);

        printf("Enter step counts for 30 days:\n");
        for (int j = 0; j < DAYS; j++) {
            scanf("%d", &members[i].steps[j]);
        }
    }

    // final print report
    printf("\n=== Monthly Step Analysis ===\n");
    analyzeSteps(members, n);

    return 0;
}
