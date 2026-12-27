#include <stdio.h>
#define MAX 100
void dfs(int start, int n, int a[MAX][MAX], int used[])  {
    int stack[MAX], top = 0;
    stack[top++] = start;
    used[start] = 1;
    while (top > 0)  {
        int v = stack[--top];
        for (int i = 0; i < n; i++)  {
            if (a[v][i] && !used[i])  {
                used[i] = 1;
                stack[top++] = i;
            }
        }
    }
}
void bfs(int start, int n, int a[MAX][MAX], int used[])  {
    int queue[MAX], head = 0, tail = 0;
    used[start] = 1;
    queue[tail++] = start;
    while (head < tail)  {
        int v = queue[head++];
        for (int i = 0; i < n; i++)  {
            if (a[v][i] && !used[i])  {
                used[i] = 1;
                queue[tail++] = i;
            }
        }
    }
}
int components_dfs(int n, int a[MAX][MAX])  {
    int used[MAX] =  {
        0
    }
    , count = 0;
    for (int i = 0; i < n; i++)  {
        if (!used[i])  {
            count++;
            dfs(i, n, a, used);
        }
    }
    return count;
}
int components_bfs(int n, int a[MAX][MAX])  {
    int used[MAX] =  {
        0
    }
    , count = 0;
    for (int i = 0; i < n; i++)  {
        if (!used[i])  {
            count++;
            bfs(i, n, a, used);
        }
    }
    return count;
}
int read_graph(const char *name, int *n, int *m, int a[MAX][MAX])  {
    FILE *file = fopen(name, "r");
    if (!file) return 0;
    if (fscanf(file, "%d%d", n, m) != 2 || *n < 1 || *n > MAX || *m < 0 || *m > *n * (*n - 1) / 2)  {
        fclose(file);
        return 0;
    }
    for (int i = 0; i < *m; i++)  {
        int x, y;
        if (fscanf(file, "%d%d", &x, &y) != 2 || x < 1 || x > *n || y < 1 || y > *n || x == y || a[x - 1][y - 1])  {
            fclose(file);
            return 0;
        }
        a[x - 1][y - 1] = a[y - 1][x - 1] = 1;
    }
    fclose(file);
    return 1;
}
int runTestFromFile(const char *filename, const char *result_name)  {
    int a[MAX][MAX] =  {
        0
    }
    , n, m;
    if (!read_graph(filename, &n, &m, a))  {
        fprintf(stderr, "Ошибка чтения: %s\n", filename);
        return 0;
    }
    FILE *out = result_name ? fopen(result_name, "w") : stdout;
    if (!out)  {
        perror(result_name);
        return 0;
    }
    fprintf(out, "Вершин: %d, рёбер: %d\n", n, m);
    fprintf(out, "Компонент связности (DFS): %d\n", components_dfs(n, a));
    fprintf(out, "Компонент связности (BFS): %d\n", components_bfs(n, a));
    if (n <= 15)  {
        fprintf(out, "Матрица смежности (%dx%d):\n", n, n);
        for (int i = 0; i < n; i++)  {
            for (int j = 0; j < n; j++) fprintf(out, "%d%s", a[i][j], j + 1 == n ? "" : " ");
            fprintf(out, "\n");
        }
    }
    else  {
        fprintf(out, "Матрица смежности: [скрыта из-за большого размера %dx%d]\n", n, n);
    }
    fprintf(out, "Матрица инцидентности:\n");
    for (int v = 0; v < n; v++)  {
        for (int x = 0; x < n; x++)  {
            for (int y = x + 1; y < n; y++)  {
                if (a[x][y]) fprintf(out, "%d ", v == x || v == y);
            }
        }
        fprintf(out, "\n");
    }
    fprintf(out, "---------------------------\n");
    if (out != stdout && fclose(out) != 0) return 0;
    return 1;
}
int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s input.txt result.txt\n", argv[0]);
        return 1;
    }
    return runTestFromFile(argv[1], argv[2]) ? 0 : 1;
}
