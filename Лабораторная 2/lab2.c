#include <stdio.h>
#define N 100
static int n,m,edge[N][N],degree[N],path[N],used[N];
static void visit(int v,int seen[N])  {
    seen[v]=1;
    for(int u=0;u<n;u++) if(edge[v][u]&&!seen[u]) visit(u,seen);
}
static int connected_nonisolated(void)  {
    int seen[N]= {
        0
    }
    ,start=0;
    while(start<n&&!degree[start]) start++;
    if(start==n) return 1;
    visit(start,seen);
    for(int v=0;v<n;v++) if(!seen[v]) return 0;
    return 1;
}
static int hamilton(int depth)  {
    if(depth==n) return edge[path[n-1]][path[0]];
    for(int v=1;v<n;v++) if(!used[v]&&edge[path[depth-1]][v])  {
        used[v]=1;
        path[depth]=v;
        if(hamilton(depth+1)) return 1;
        used[v]=0;
    }
    return 0;
}
static int unequal_bipartition(void)  {
    int color[N],queue[N],count[2]= {
        0,0
    }
    ;
    for(int i=0;i<n;i++) color[i]=-1;
    for(int start=0;start<n;start++) if(color[start]<0)  {
        int head=0,tail=0;
        color[start]=0;
        count[0]++;
        queue[tail++]=start;
        while(head<tail)  {
            int v=queue[head++];
            for(int u=0;u<n;u++) if(edge[v][u])  {
                if(color[u]<0)  {
                    color[u]=1-color[v];
                    count[color[u]]++;
                    queue[tail++]=u;
                }
                else if(color[u]==color[v]) return 0;
            }
        }
    }
    return count[0]!=count[1];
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
    if(fscanf(in,"%d%d",&n,&m)!=2 || n<1 || n>N || m<0 || m>n*(n-1)/2)  {
        fprintf(stderr,"Invalid graph header\n");
        fclose(in);
        return 1;
    }
    for(int i=0;i<m;i++)  {
        int a,b;
        if(fscanf(in,"%d%d",&a,&b)!=2 || a<1 || a>n || b<1 || b>n || a==b || edge[a-1][b-1])  {
            fprintf(stderr,"Invalid edge %d\n",i+1);
            fclose(in);
            return 1;
        }
        a--;
        b--;
        edge[a][b]=edge[b][a]=1;
        degree[a]++;
        degree[b]++;
    }
    fclose(in);
    int euler=m>0 && connected_nonisolated();
    for(int v=0;v<n;v++) if(degree[v]%2) euler=0;
    FILE *out=fopen(argv[2],"w");
    if(!out)  {
        perror(argv[2]);
        return 1;
    }
    fprintf(out,"n=%d m=%d\nEuler=%s\n",n,m,euler?"YES":"NO");
    if(euler)  {
        static int copy[N][N],stack[N*N],cycle[N*N];
        int top=0,length=0,start=0;
        for(int i=0;i<n;i++) for(int j=0;j<n;j++) copy[i][j]=edge[i][j];
        while(start<n&&!degree[start]) start++;
        stack[top++]=start;
        while(top)  {
            int v=stack[top-1],u=0;
            while(u<n&&!copy[v][u]) u++;
            if(u<n)  {
                copy[v][u]=copy[u][v]=0;
                stack[top++]=u;
            }
            else cycle[length++]=stack[--top];
        }
        fprintf(out,"Euler cycle: ");
        for(int i=length-1;i>=0;i--) fprintf(out,"%s%d",i==length-1?"":" -> ",cycle[i]+1);
        fprintf(out,"\n");
    }
    int possible=n>=3;
    for(int v=0;v<n;v++) if(degree[v]<2) possible=0;
    int seen[N]= {
        0
    }
    ;
    visit(0,seen);
    for(int v=0;v<n;v++) if(!seen[v]) possible=0;
    if(unequal_bipartition()) possible=0;
    path[0]=0;
    used[0]=1;
    int found=possible&&hamilton(1);
    fprintf(out,"Hamilton=%s\n",found?"YES":"NO");
    if(found)  {
        fprintf(out,"Hamilton cycle: ");
        for(int i=0;i<n;i++) fprintf(out,"%s%d",i?" -> ":"",path[i]+1);
        fprintf(out," -> 1\n");
    }
    fclose(out);
    return 0;
}
