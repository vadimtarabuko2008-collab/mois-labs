#include <stdio.h>
#define N 100
#define M 5000
static int directed[N][N], undirected[N][N];
static int seen[N],order[N],orderCount,group[N],groupCount;
static int tin[N],low[N],timer,cut[N],bridge[N][N];
static int eu[M],ev[M],edgeTop,blockCount;
static FILE *out;
static void dfs1(int v,int n)  {
    seen[v]=1;
    for(int u=0;u<n;u++) if(directed[v][u]&&!seen[u]) dfs1(u,n);
    order[orderCount++]=v;
}
static void dfs2(int v,int n,int id)  {
    group[v]=id;
    for(int u=0;u<n;u++) if(directed[u][v]&&!group[u]) dfs2(u,n,id);
}
static void printBlock(int stopU,int stopV)  {
    int vertices[N]= {
        0
    }
    ,a,b;
    do  {
        a=eu[--edgeTop];
        b=ev[edgeTop];
        vertices[a]=vertices[b]=1;
    }
    while(edgeTop>0 && !(a==stopU && b==stopV));
    fprintf(out,"Block %d:",++blockCount);
    for(int i=0;i<N;i++) if(vertices[i]) fprintf(out," %d",i+1);
    fprintf(out,"\n");
}
static void dfsBlocks(int v,int parent,int n)  {
    tin[v]=low[v]=++timer;
    int children=0;
    for(int u=0;u<n;u++) if(undirected[v][u])  {
        if(u==parent) continue;
        if(tin[u] && tin[u]<tin[v])  {
            if(tin[u]<low[v]) low[v]=tin[u];
            eu[edgeTop]=v;
            ev[edgeTop++]=u;
        }
        else if(!tin[u])  {
            eu[edgeTop]=v;
            ev[edgeTop++]=u;
            children++;
            dfsBlocks(u,v,n);
            if(low[u]<low[v]) low[v]=low[u];
            if(low[u]>tin[v]) bridge[v][u]=bridge[u][v]=1;
            if(parent>=0 && low[u]>=tin[v]) cut[v]=1;
            if(low[u]>=tin[v]) printBlock(v,u);
        }
    }
    if(parent<0 && children>1) cut[v]=1;
}
int main(int argc,char **argv)  {
    if(argc!=3)  {
        fprintf(stderr,"Usage: %s input.txt result.txt\n",argv[0]);
        return 1;
    }
    FILE *in=fopen(argv[1],"r");
    if(!in)  {
        perror(argv[1]);
        return 1;
    }
    int n,m;
    if(fscanf(in,"%d%d",&n,&m)!=2 || n<1 || n>N || m<0 || m>n*(n-1))  {
        fprintf(stderr,"Invalid directed graph header\n");
        fclose(in);
        return 1;
    }
    int directedN=n,directedM=m;
    for(int i=0;i<m;i++)  {
        int a,b;
        if(fscanf(in,"%d%d",&a,&b)!=2 || a<1 || a>n || b<1 || b>n || a==b || directed[a-1][b-1])  {
            fprintf(stderr,"Invalid arc\n");
            fclose(in);
            return 1;
        }
        directed[a-1][b-1]=1;
    }
    if(fscanf(in,"%d%d",&n,&m)!=2 || n<1 || n>N || m<0 || m>n*(n-1)/2 || m>M)  {
        fprintf(stderr,"Invalid undirected graph header\n");
        fclose(in);
        return 1;
    }
    for(int i=0;i<m;i++)  {
        int a,b;
        if(fscanf(in,"%d%d",&a,&b)!=2 || a<1 || a>n || b<1 || b>n || a==b || undirected[a-1][b-1])  {
            fprintf(stderr,"Invalid edge\n");
            fclose(in);
            return 1;
        }
        undirected[a-1][b-1]=undirected[b-1][a-1]=1;
    }
    fclose(in);
    out=fopen(argv[2],"w");
    if(!out)  {
        perror(argv[2]);
        return 1;
    }
    for(int v=0;v<directedN;v++) if(!seen[v]) dfs1(v,directedN);
    for(int i=orderCount-1;i>=0;i--) if(!group[order[i]]) dfs2(order[i],directedN,++groupCount);
    fprintf(out,"Directed graph: n=%d m=%d\nStrongly connected components: %d\n",directedN,directedM,groupCount);
    for(int id=1;id<=groupCount;id++)  {
        fprintf(out,"SCC %d:",id);
        for(int v=0;v<directedN;v++) if(group[v]==id) fprintf(out," %d",v+1);
        fprintf(out,"\n");
    }
    fprintf(out,"\nUndirected graph: n=%d m=%d\n",n,m);
    fprintf(out,"Blocks:\n");
    for(int v=0;v<n;v++) if(!tin[v])  {
        int degree=0;
        for(int u=0;u<n;u++) degree+=undirected[v][u];
        if(!degree) fprintf(out,"Block %d: %d (isolated vertex)\n",++blockCount,v+1);
        else dfsBlocks(v,-1,n);
    }
    fprintf(out,"Articulation points:");
    int count=0;
    for(int v=0;v<n;v++) if(cut[v])  {
        fprintf(out," %d",v+1);
        count++;
    }
    if(!count) fprintf(out," none");
    fprintf(out,"\nBridges:");
    count=0;
    for(int v=0;v<n;v++) for(int u=v+1;u<n;u++) if(bridge[v][u])  {
        fprintf(out," (%d,%d)",v+1,u+1);
        count++;
    }
    if(!count) fprintf(out," none");
    fprintf(out,"\n");
    fclose(out);
    return 0;
}
