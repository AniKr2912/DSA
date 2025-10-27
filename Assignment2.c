#include <stdio.h>
#include <string.h>

int main() {
    int m, n;
    printf("Enter number of rows and columns: ");
    scanf("%d %d", &m, &n);

    char grid[m][n + 1];  
    printf("Enter the grid :\n");
    for (int i = 0; i < m; i++) {
        scanf("%s", grid[i]);
    }

    char word[50];
    printf("Enter the target word: ");
    scanf("%s", word);

    int found = 0;

     //Horizontal search is left to right
    for (int i = 0; i < m; i++) {
        for (int j = 0; grid[i][j] != '\0'; j++) {
            int k = 0;
            while (grid[i][j + k] != '\0' && word[k] != '\0' && grid[i][j + k] == word[k]) {
                k++;
            }
            if (word[k] == '\0') { 
                printf("Start: (%d,%d) End: (%d,%d)\n", i, j, i, j + k - 1);
                found = 1;
            }
        }
    }

    // Vertical search is top to bottom
    for (int i = 0; i < m; i++) {
        for (int j = 0; grid[i][j] != '\0'; j++) {
            int k = 0;
            while ((i + k) < m && word[k] != '\0' && grid[i + k][j] == word[k]) {
                k++;
            }
            if (word[k] == '\0') {
                printf("Start: (%d,%d) End: (%d,%d)\n", i, j, i + k - 1, j);
                found = 1;
            }
        }
    }

    if (!found) {
        printf("Word not found\n");
    }

    return 0;
}
