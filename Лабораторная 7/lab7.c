#include <stdio.h>
#include <limits.h>
#define N 100
static int p[N],seen[N];
static unsigned long long gcd(unsigned long long a,unsigned long long b) {
    while(b) {
        unsigned long long t=a%b;
        a=b;
        b=t;
    }
    return a;
}
static int order(int x,int m) {
    int v=x,count=1;
    while(v!=0) {
        v=(v+x)%m;
        count++;
    }
    return count;
}
static int powmod(int a,int e,int m) {
    int r=1;
    while(e-- >0)r=r*a%m;
    return r;
}
int main(int argc,char **argv) {
    if(argc!=3) {
        fprintf(stderr,"Usage: %s input.txt result.txt\n",argv[0]);
        return 1;
    }
    FILE *in=fopen(argv[1],"r");
    if(!in) {
        perror(argv[1]);
        return 1;
    }
    int n,m,check[N]= {
        0
    }
    ;
    if(fscanf(in,"%d",&n)!=1||n<1||n>N) {
        fprintf(stderr,"Invalid permutation size\n");
        fclose(in);
        return 1;
    }
    for(int i=0;i<n;i++) {
        if(fscanf(in,"%d",&p[i])!=1||p[i]<1||p[i]>n||check[p[i]-1]) {
            fprintf(stderr,"Invalid permutation\n");
            fclose(in);
            return 1;
        }
        check[p[i]-1]=1;
    }
    if(fscanf(in,"%d",&m)!=1||m<2||m>N) {
        fprintf(stderr,"Invalid group modulus\n");
        fclose(in);
        return 1;
    }
    fclose(in);
    FILE *out=fopen(argv[2],"w");
    if(!out) {
        perror(argv[2]);
        return 1;
    }
    fprintf(out,"Permutation of %d elements:\n",n);
    int cycles=0,transpositions=0,overflow=0;
    unsigned long long degree=1;
    for(int i=0;i<n;i++)if(!seen[i]) {
        int v=i,length=0;
        fprintf(out,"  (");
        do {
            fprintf(out,"%s%d",length?" ":"",v+1);
            seen[v]=1;
            length++;
            v=p[v]-1;
        }
        while(v!=i);
        fprintf(out,")\n");
        cycles++;
        transpositions+=length-1;
        unsigned long long g=gcd(degree,(unsigned long long)length),factor=(unsigned long long)length/g;
        if(degree>ULLONG_MAX/factor)overflow=1;
        else if(!overflow)degree*=factor;
    }
    long inversions=0;
    for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)if(p[i]>p[j])inversions++;
    fprintf(out,"Permutation order: ");
    if(overflow)fprintf(out,"too large for 64-bit integer\n");
    else fprintf(out,"%llu\n",degree);
    fprintf(out,"Cycles: %d; transpositions: %d; inversions: %ld\n",cycles,transpositions,inversions);
    fprintf(out,"Parity by transpositions: %s\n",transpositions%2?"ODD":"EVEN");
    fprintf(out,"Parity by inversions: %s\n",inversions%2?"ODD":"EVEN");
    fprintf(out,"\nGroup Z_%d under addition modulo %d\nCayley table:\n   ",m,m);
    for(int x=0;x<m;x++)fprintf(out,"%3d",x);
    fprintf(out,"\n");
    for(int x=0;x<m;x++) {
        fprintf(out,"%2d ",x);
        for(int y=0;y<m;y++)fprintf(out,"%3d",(x+y)%m);
        fprintf(out,"\n");
    }
    fprintf(out,"Identity: 0\nElement: inverse, order\n");
    for(int x=0;x<m;x++)fprintf(out,"%d: %d, %d\n",x,(m-x)%m,order(x,m));
    fprintf(out,"Cyclic: YES (generator 1)\nSubgroups:\n");
    for(int d=1;d<=m;d++)if(m%d==0) {
        int step=m/d;
        fprintf(out,"  order %d, elements:",d);
        for(int k=0;k<d;k++)fprintf(out," %d",k*step);
        fprintf(out,"; generators:");
        for(int k=0;k<d;k++)if(order(k*step,m)==d)fprintf(out," %d",k*step);
        fprintf(out,"\n  cosets:\n");
        for(int r=0;r<step;r++) {
            fprintf(out,"    %d+H:",r);
            for(int k=0;k<d;k++)fprintf(out," %d",(r+k*step)%m);
            fprintf(out,"\n");
        }
        fprintf(out,"  quotient has %d elements\n",step);
    }
    int chosen = 1;
    for (int d = 2; d < m; d++)  {
        if (m % d == 0)  {
            chosen = d;
            break;
        }
    }
    int step = m / chosen;
    fprintf(out,"Cayley table for subgroup H=<%d>:\n",step);
    for(int x=0;x<chosen;x++) {
        for(int y=0;y<chosen;y++)fprintf(out,"%3d",(x+y)*step%m);
        fprintf(out,"\n");
    }
    fprintf(out,"Quotient Z_%d/H, H=<%d>, coset representatives 0..%d:\n",m,step,step-1);
    for(int x=0;x<step;x++) {
        for(int y=0;y<step;y++)fprintf(out,"%3d",(x+y)%step);
        fprintf(out,"\n");
    }
    fprintf(out,"\nHomomorphism 1: Z_8 -> {1,2,3,4} under multiplication mod 5, f(x)=2^x mod 5\n");
    for(int x=0;x<8;x++)fprintf(out,"f(%d)=%d%s",x,powmod(2,x,5),x==7?"\n":"  ");
    fprintf(out,"Kernel: {0,4}; image: {1,2,3,4}; not injective, surjective\n");
    fprintf(out,"Homomorphism 2: Z_4 -> {1,3,9,27} under multiplication mod 80, f(x)=3^x mod 80\n");
    for(int x=0;x<4;x++)fprintf(out,"f(%d)=%d%s",x,powmod(3,x,80),x==3?"\n":"  ");
    fprintf(out,"Kernel: {0}; image: {1,3,9,27}; isomorphism\n");
    fclose(out);
    return 0;
}
