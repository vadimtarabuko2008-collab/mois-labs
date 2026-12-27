#include <stdio.h>
#define N 100
int child[2][N][2], size[2], height[2][N], balanced[2][N], seen[2][N];
FILE *out;
int readTree(FILE *in, int t)  {
    int parent[N] =  {
        0
    }
    ;
    if (fscanf(in, "%d", &size[t]) != 1 || size[t] < 1 || size[t] > N) return 0;
    for (int v = 0; v < size[t]; v++) child[t][v][0] = child[t][v][1] = -1;
    for (int i = 1; i < size[t]; i++)  {
        int p, c;
        if (fscanf(in, "%d%d", &p, &c) != 2 || p < 1 || p > size[t] || c < 2 || c > size[t] || p == c) return 0;
        p--;
        c--;
        if (parent[c] || child[t][p][1] >= 0) return 0;
        parent[c] = 1;
        if (child[t][p][0] < 0) child[t][p][0] = c;
        else child[t][p][1] = c;
    }
    return 1;
}
int analyze(int t, int v)  {
    if (v < 0) return 0;
    if (seen[t][v]) return -1;
    seen[t][v] = 1;
    int x = child[t][v][0], y = child[t][v][1];
    int a = analyze(t, x), b = analyze(t, y);
    if (a < 0 || b < 0) return -1;
    height[t][v] = 1 + (a > b ? a : b);
    balanced[t][v] = a-b <= 1 && b-a <= 1 && (x < 0 || balanced[t][x]) && (y < 0 || balanced[t][y]);
    return height[t][v];
}
int isomorphic(int x, int y)  {
    if (x < 0 || y < 0) return x == y;
    int a = child[0][x][0], b = child[0][x][1];
    int c = child[1][y][0], d = child[1][y][1];
    return (isomorphic(a,c) && isomorphic(b,d)) || (isomorphic(a,d) && isomorphic(b,c));
}
void traversal(int t, int v, int mode)  {
    if (v < 0) return;
    if (mode == 0) fprintf(out, " %d", v+1);
    traversal(t, child[t][v][0], mode);
    if (mode == 1) fprintf(out, " %d", v+1);
    traversal(t, child[t][v][1], mode);
    if (mode == 2) fprintf(out, " %d", v+1);
}
int main(int argc, char **argv)  {
    if (argc != 3) return 1;
    FILE *in = fopen(argv[1], "r");
    if (!in) return 2;
    if (!readTree(in,0) || !readTree(in,1))  {
        fclose(in);
        return 3;
    }
    fclose(in);
    for (int t = 0; t < 2; t++)  {
        if (analyze(t,0) < 0) return 3;
        for (int v = 0; v < size[t]; v++) if (!seen[t][v]) return 3;
    }
    out = fopen(argv[2], "w");
    if (!out) return 4;
    for (int t = 0; t < 2; t++)  {
        fprintf(out,"Tree %d: height=%d balanced=%s\n", t+1,height[t][0],balanced[t][0]?"YES":"NO");
        const char *names[] =  {
            "preorder:", "inorder:", "postorder:"
        }
        ;
        for (int m = 0; m < 3; m++)  {
            fprintf(out,"%s",names[m]);
            traversal(t,0,m);
            fprintf(out,"\n");
        }
    }
    fprintf(out,"Isomorphic=%s\n",isomorphic(0,0)?"YES":"NO");
    return fclose(out) == 0 ? 0 : 4;
}
