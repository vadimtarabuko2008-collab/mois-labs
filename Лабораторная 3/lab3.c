#include <stdio.h>
#include <limits.h>
#define N 100
#define INF (LLONG_MAX / 4)
int main(int argc, char **argv)  {
    static long long edge[N][N], fw[N][N], dist[N];
    static int prev[N], used[N], next[N][N];
    int n, m, start;
    if (argc != 3)  {
        fprintf(stderr, "Usage: %s input.txt result.txt\n", argv[0]);
        return 1;
    }
    FILE *in = fopen(argv[1], "r");
    if (!in)  {
        perror(argv[1]);
        return 1;
    }
    if (fscanf(in, "%d%d%d", &n, &m, &start) != 3 || n < 1 || n > N || m < 0 || m > n*(n-1)/2 || start < 1 || start > n)  {
        fprintf(stderr, "Invalid graph header\n");
        fclose(in);
        return 1;
    }
    for (int i=0; i<n; i++) for (int j=0; j<n; j++) edge[i][j] = fw[i][j] = (i==j ? 0 : INF);
    for (int i=0; i<m; i++)  {
        int a,b;
        long long w;
        if (fscanf(in, "%d%d%lld", &a,&b,&w)!=3 || a<1 || a>n || b<1 || b>n || a==b || w<0 || w>=INF/N || edge[a-1][b-1]!=INF)  {
            fprintf(stderr, "Invalid edge %d\n", i+1);
            fclose(in);
            return 1;
        }
        edge[a-1][b-1] = edge[b-1][a-1] = w;
        fw[a-1][b-1] = fw[b-1][a-1] = w;
    }
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) next[i][j]=fw[i][j]==INF?-1:j;
    fclose(in);
    for (int i=0; i<n; i++)  {
        dist[i]=INF;
        prev[i]=-1;
    }
    dist[start-1]=0;
    for (int step=0; step<n; step++)  {
        int v=-1;
        for (int i=0; i<n; i++) if (!used[i] && (v<0 || dist[i]<dist[v])) v=i;
        if (v<0 || dist[v]==INF) break;
        used[v]=1;
        for (int u=0; u<n; u++) if (!used[u] && edge[v][u]!=INF && dist[v]+edge[v][u]<dist[u])  {
            dist[u]=dist[v]+edge[v][u];
            prev[u]=v;
        }
    }
    for (int k=0; k<n; k++) for (int i=0; i<n; i++) for (int j=0; j<n; j++) if (fw[i][k]!=INF && fw[k][j]!=INF && fw[i][k]+fw[k][j]<fw[i][j])  {
        fw[i][j]=fw[i][k]+fw[k][j];
        next[i][j]=next[i][k];
    }
    FILE *out=fopen(argv[2],"w");
    if (!out)  {
        perror(argv[2]);
        return 1;
    }
    int agreement=1;
    fprintf(out,"n=%d m=%d start=%d\n",n,m,start);
    for (int target=0; target<n; target++)  {
        if (dist[target]!=fw[start-1][target]) agreement=0;
        fprintf(out,"%d: ",target+1);
        if (dist[target]==INF)  {
            fprintf(out,"no path\n");
            continue;
        }
        int path[N], len=0, v=target;
        while (v>=0 && len<n)  {
            path[len++]=v+1;
            v=prev[v];
        }
        fprintf(out,"distance=%lld path=",dist[target]);
        for (int i=len-1; i>=0; i--) fprintf(out,"%s%d",i==len-1?"":" -> ",path[i]);
        fprintf(out,"\n");
    }
    fprintf(out, "Floyd paths:\n");
    for (int target = 0; target < n; target++)  {
        fprintf(out, "%d: ", target + 1);
        if (next[start-1][target] < 0)  {
            fprintf(out, "no path\n");
            continue;
        }
        fprintf(out, "distance=%lld path=%d", fw[start-1][target], start);
        int v = start - 1;
        while (v != target)  {
            v = next[v][target];
            fprintf(out, " -> %d", v+1);
        }
        fprintf(out, "\n");
    }
    fprintf(out,"Dijkstra/Floyd agreement=%s\n",agreement?"YES":"NO");
    fclose(out);
    return agreement?0:2;
}
