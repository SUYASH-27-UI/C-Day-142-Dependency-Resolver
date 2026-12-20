
#include <stdio.h>

#define MAX 20

int graph[MAX][MAX];
int visited[MAX];
int stack[MAX];
int top = -1;
int cycle = 0;
int n;

void dfs(int node, int state[]) {
    if (cycle)
        return;

    state[node] = 1;

    for (int i = 0; i < n; i++) {
        if (graph[node][i]) {
            if (state[i] == 1) {
                cycle = 1;
                return;
            }

            if (state[i] == 0) {
                dfs(i, state);
            }
        }
    }

    state[node] = 2;
    stack[++top] = node;
}

int main() {
    int state[MAX] = {0};

    printf("Enter number of tasks: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX) {
        printf("Invalid number of tasks.\n");
        return 1;
    }

    printf("\nEnter dependency count: ");
    int edges;
    scanf("%d", &edges);

    printf("\nEnter dependencies (A B means A before B):\n");

    for (int i = 0; i < edges; i++) {
        int a, b;

        scanf("%d %d", &a, &b);

        if (a < 1 || a > n || b < 1 || b > n) {
            printf("Invalid task number.\n");
            return 1;
        }

        graph[a - 1][b - 1] = 1;
    }

    for (int i = 0; i < n; i++) {
        if (state[i] == 0) {
            dfs(i, state);
        }
    }

    if (cycle) {
        printf("\nCircular dependency detected!\n");
        printf("Execution order cannot be generated.\n");
    } else {
        printf("\nValid execution order:\n");

        while (top >= 0) {
            printf("Task %d", stack[top--] + 1);

            if (top >= 0)
                printf(" -> ");
        }

        printf("\n");
    }

    return 0;
}
