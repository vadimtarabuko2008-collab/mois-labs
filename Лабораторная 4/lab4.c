#include <stdio.h>
#include <stdlib.h>
#define N 100
#define M 5000
#define INF 1000000000
typedef struct  {
    int u,v,w;
}
Edge;
static int parent[N];
static int find(int x)  {
    while (parent[x] != x)  {
        x = parent[x];
    }
    return x;
}
static int compare(const void *aa,const void *bb)  {
    const Edge *a=aa,*b=bb;
    if(a->w!=b->w) return a->w<b->w?-1:1;
    if(a->u!=b->u) return a->u-b->u;
    return a->v-b->v;
}
int main(int argc,char **argv)  {
    static int weight[N][N],selected[N],best[N],from[N];
    Edge edges[M],primEdges[N],kruskalEdges[N];
    int n,m;
    if(argc!=3)  {
        fprintf(stderr,"Usage: %s input.txt result.txt\n",argv[0]);
        return 1;
    }
    FILE *in=fopen(argv[1],"r");
    if(!in)  {
        perror(argv[1]);
        return 1;
    }
    if(fscanf(in,"%d%d",&n,&m)!=2 || n<1 || n>N || m<0 || m>n*(n-1)/2 || m>M)  {
        fprintf(stderr,"Invalid graph header\n");
        fclose(in);
        return 1;
    }
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) weight[i][j]=INF;
    for(int i=0;i<m;i++)  {
        int a,b,w;
        if(fscanf(in,"%d%d%d",&a,&b,&w)!=3 || a<1 || a>n || b<1 || b>n || a==b || w<0 || w>=INF || weight[a-1][b-1]!=INF)  {
            fprintf(stderr,"Invalid edge %d\n",i+1);
            fclose(in);
            return 1;
        }
        a--;
        b--;
        weight[a][b]=weight[b][a]=w;
        edges[i]=(Edge) {
            a,b,w
        }
        ;
    }
    fclose(in);
    for(int i=0;i<n;i++)  {
        best[i]=INF;
        from[i]=-1;
        parent[i]=i;
    }
    best[0]=0;
    long long primWeight=0;
    int primCount=0;
    for(int step=0;step<n;step++)  {
        int v=-1;
        for(int i=0;i<n;i++) if(!selected[i] && (v<0 || best[i]<best[v])) v=i;
        if(v<0 || best[v]==INF)  {
            fprintf(stderr,"Graph is disconnected\n");
            return 2;
        }
        selected[v]=1;
        if(from[v]>=0)  {
            primEdges[primCount++]=(Edge) {
                from[v],v,best[v]
            }
            ;
            primWeight+=best[v];
        }
        for(int u=0;u<n;u++) if(!selected[u] && weight[v][u]<best[u])  {
            best[u]=weight[v][u];
            from[u]=v;
        }
    }
    qsort(edges,m,sizeof(Edge),compare);
    long long kruskalWeight=0;
    int kruskalCount=0;
    for(int i=0;i<m && kruskalCount<n-1;i++)  {
        int a=find(edges[i].u),b=find(edges[i].v);
        if(a!=b)  {
            parent[a]=b;
            kruskalEdges[kruskalCount++]=edges[i];
            kruskalWeight+=edges[i].w;
        }
    }
    FILE *out=fopen(argv[2],"w");
    if(!out)  {
        perror(argv[2]);
        return 1;
    }
    fprintf(out,"n=%d m=%d\nPrim: total weight=%lld\n",n,m,primWeight);
    for(int i=0;i<primCount;i++) fprintf(out,"  %d -- %d, weight %d\n",primEdges[i].u+1,primEdges[i].v+1,primEdges[i].w);
    fprintf(out,"Kruskal: total weight=%lld\n",kruskalWeight);
    for(int i=0;i<kruskalCount;i++) fprintf(out,"  %d -- %d, weight %d\n",kruskalEdges[i].u+1,kruskalEdges[i].v+1,kruskalEdges[i].w);
    fprintf(out,"Agreement=%s\n",primWeight==kruskalWeight && primCount==n-1 && kruskalCount==n-1?"YES":"NO");
    fclose(out);
    return primWeight==kruskalWeight && kruskalCount==n-1?0:3;
}
