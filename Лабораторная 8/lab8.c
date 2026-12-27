#include <stdio.h>
#include <stdlib.h>
#define MAX 12
int n, position[MAX];
unsigned long long count;
FILE *out;
int allowed(int row, int col)  {
    for (int r = 0; r < row; r++)  {
        if (position[r] == col || abs(position[r]-col) == row-r) return 0;
    }
    return 1;
}
void search(int row)  {
    if (row == n)  {
        count++;
        for (int r = 0; r < n; r++) fprintf(out,"%d%c",position[r]+1,r+1==n?'\n':' ');
        return;
    }
    for (int col = 0; col < n; col++)  {
        if (allowed(row,col))  {
            position[row] = col;
            search(row+1);
        }
    }
}
int main(int argc, char **argv)  {
    if (argc != 3)  {
        fprintf(stderr,"Usage: %s n result.txt\n",argv[0]);
        return 1;
    }
    char extra;
    if (sscanf(argv[1],"%d%c",&n,&extra) != 1 || n < 1 || n > MAX) return 2;
    out = fopen(argv[2],"w");
    if (!out) return 3;
    search(0);
    fprintf(out,"n=%d solutions=%llu\n",n,count);
    return fclose(out) == 0 ? 0 : 4;
}
