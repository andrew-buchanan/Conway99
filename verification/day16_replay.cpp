// MATH-DAY16 r1. Adapt independent AUDIT-CONE-20261216 checker to
// three connected unicyclic shapes, with no preserved opposite pairs.
// C++20 -O3 -mpopcnt. Standard output is a JSON object only on completion.
// Sites are 4*cell + central colour. During the last stage bits 40..43
// encode central witnesses, bits 44..53 encode near sign witnesses.
// This checks necessary conditions. An empty search establishes the obstruction.
#include <algorithm>
#include <chrono>
#include <array>
#include <cassert>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <vector>
using namespace std;
using B=uint64_t;
using P=array<int,4>;
using D=array<B,5>;
B bit(int i){return B(1)<<i;}
int low(B b){assert(b);return countr_zero(b);}
int take(B& b){int i=low(b);b&=b-1;return i;}
constexpr B sites=(B(1)<<40)-1;
struct Cell{int i,j,axes;};
Cell c[10];
int idx[5][5],n; // first n cells are rooks
vector<P> permutations;
struct Sym{array<int,10> cell;P col;};
vector<Sym> sym;
struct Link{int e,f,t;}; // disjoint rook pair and remaining axis
vector<Link> links;
vector<int> misses[10];
int opp[10]; // xor index
B adj[40],incident[5];
int need[40][4];
struct Counts{
    long long assignments=0,reps=0,charged=0,grids=0,fill=0,leaves=0;
} num;
using Timer=chrono::steady_clock;
Timer::time_point origin;
double elapsed(){return chrono::duration<double>(Timer::now()-origin).count();}
void guard(){
    static unsigned steps=0;
    if((++steps&65535)==0 && elapsed()>=232){
        fprintf(stderr,"INCOMPLETE at %.6f seconds; partial reps=%lld charged=%lld grids=%lld fill=%lld\n",
          elapsed(),num.reps,num.charged,num.grids,num.fill);
        exit(3);
    }
}
int residual(int u,int v){
    return 2-int((adj[u]>>v)&1)-popcount(adj[u]&adj[v]);
}
void edge(int u,int v){adj[u]^=bit(v);adj[v]^=bit(u);}
void charge(int u,int v,int change){
    edge(u,v);
    need[u][v%4]+=change;
    need[v][u%4]+=change;
}

// Catalogue of balanced positive halves on each axis. Each bit of a
// domain D[t] indexes one of these masks. Anchor the LAST incident cell.
vector<B> halfmask[5];
B pos[5][40],base[5],compatible[5][46][5];
void halves(int t,int e,B m){
    if(e==10){
        for(int x=0;x<4;x++)if(popcount(m&(0x1111111111ULL<<x))!=2)return;
        if(!(m&bit(4*((63-countl_zero(incident[t]))/4))))return;
        halfmask[t].push_back(m);
    }else if(c[e].axes&(1<<t)){
        for(B b:{3,5,6,9,10,12})halves(t,e+1,m|(b<<(4*e)));
    }else halves(t,e+1,m);
}
void catalogs(){
    for(int t=0;t<5;t++){
        incident[t]=0;
        for(int i=0;i<10;i++)if(c[i].axes&(1<<t))incident[t]|=15ULL<<(4*i);
        halfmask[t].clear();
        halves(t,0,0);
        assert(halfmask[t].size()==45);
        base[t]=bit(45)-1;
        for(int u=0;u<40;u++){
            pos[t][u]=0;
            for(int h=0;h<45;h++)if(halfmask[t][h]&bit(u))pos[t][u]|=bit(h);
        }
    }
    for(int t=0;t<5;t++)for(int h=0;h<45;h++)for(int s=0;s<5;s++){
        B b=0;
        for(int g=0;g<45;g++)if(popcount(halfmask[t][h]&halfmask[s][g])==1)b|=bit(g);
        compatible[t][h][s]=b;
    }
}

// One unary two-bit field per sign. Intersection and popcount compute
// the sum of componentwise minima without arithmetic carries.
B H[40],half[10],quota[40];
bool permits(int u,int v){
    int r=residual(u,v);
    return r>=0 && r<=popcount(H[u]&H[v]);
}
B capacities(int u){
    B z=0;
    for(int s=0;s<10;s++){
        int a=2-int((incident[s/2]>>u)&1)-popcount(adj[u]&half[s]);
        if(a<0)return bit(32);
        z|=(bit(a)-1)<<(2*s);
    }
    return z;
}
// Test adding the undirected edge u,v. Each becomes a new common
// neighbour of the other and each of its previous site neighbours.
bool allowed(int u,int v){
    if(residual(u,v)<1)return false;
    for(B m=adj[u]&sites;m;)if(residual(v,take(m))<1)return false;
    for(B m=adj[v]&sites;m;)if(residual(u,take(m))<1)return false;
    return true;
}
void finish(int u,int x,int first){
    guard();
    if(u==40){
        num.leaves++;
        for(int v=4*n;v<40;v++)for(int w=0;w<v;w++)if(!permits(v,w))return;
        fprintf(stderr,"SURVIVOR\n");exit(2);
    }
    if(x==4){
        // v and all previous sites now have final neighbourhoods.
        for(int v=0;v<u;v++)if(!permits(v,u))return;
        finish(u+1,0,u+2);return;
    }
    if(!need[u][x]){
        finish(u,x+1,u+1);return;
    }
    for(int v=(first/4)*4+x;v<40;v+=4){
        if(v<first || !need[v][u%4] || !(H[u]&quota[v]) || !(H[v]&quota[u]))continue;
        // Both signs at each target must have room (one low bit per
        // incident sign). No near witness is added after this point.
        if((H[u]&quota[v])!=quota[v] || (H[v]&quota[u])!=quota[u] || !allowed(u,v))continue;
        B a=H[u],b=H[v];
        charge(u,v,-1); H[u]=capacities(u);H[v]=capacities(v);
        assert((H[u]|H[v])<bit(20));
        finish(u,x,v+1);
        charge(u,v,1);H[u]=a;H[v]=b;
    }
}
void grid(){
    num.grids++;
    for(int u=0;u<40;u++){
        H[u]=capacities(u);
        if(H[u]>=bit(20))return;
    }
    for(int u=0;u<40;u++){
        quota[u]=0;
        for(int s=0;s<10;s++)if(half[s]&bit(u)){
            adj[u]|=bit(44+s);quota[u]|=bit(2*s);
        }
    }
    bool ok=true;
    for(int u=0;u<40 && ok;u++)for(int v=0;v<u;v++){
        if(u<4*n?!permits(u,v):residual(u,v)<0){ok=false;break;}
    }
    if(ok){num.fill++;finish(4*n,0,4*n+1);}
    for(int u=0;u<40;u++)adj[u]&=bit(44)-1;
}
void signs(D d,int todo){
    guard();
    if(!todo){grid();return;}
    int t=countr_zero(unsigned(todo));
    for(int s=t+1;s<5;s++)if((todo>>s&1)&&popcount(d[s])<popcount(d[t]))t=s;
    todo^=1<<t;
    for(B b=d[t];b;){
        int h=take(b); D a=d;
        bool ok=true;
        for(int s=0;s<5;s++)if(todo>>s&1){
            a[s]&=compatible[t][h][s]; if(!a[s]){ok=false;break;}
        }
        if(ok){
            half[2*t]=halfmask[t][h];half[2*t+1]=half[2*t]^incident[t];
            signs(a,todo);
        }
    }
}

// Once the two disjoint rooks are charged, a site in either has
// exactly two passive neighbours on t, since exactly one of the three
// exterior neighbours lies in the other rook. If j are positive,
// h has fields (2-j,j). For pair residual r, require |j-k| <= 2-r.
bool fifth(int e,int f,int t,D& d){
    B zero[8],two[8];
    for(int i=0;i<8;i++){
        B m=adj[4*(i<4?e:f)+i%4]&incident[t];
        assert(popcount(m)==2);
        B p=pos[t][take(m)],q=pos[t][low(m)];
        zero[i]=~(p|q);two[i]=p&q;
    }
    B a=d[t];
    for(int i=0;i<4;i++)for(int j=4;j<8;j++){
        int r=residual(4*e+i,4*f+j-4);
        assert(r>=0);
        if(r==2)a&=~((zero[i]^zero[j])|(two[i]^two[j]));
        if(r==1)a&=~((zero[i]&two[j])|(two[i]&zero[j]));
        if(!a)return false;
    }
    d[t]=a;return true;
}
int orderR[10];
// Pre-filter using tests that are necessary already before the grid()
// loop. Site adjacency only increases, so negatives cannot be repaired.
bool filter(int u,D& d){
    for(int v=0;v<40;v++)if(v!=u){
        int r=residual(u,v);
        if(r<0)return false;
        if(!r){
            unsigned common=c[u/4].axes&c[v/4].axes;
            while(common){
                int t=countr_zero(common);common&=common-1;
                d[t]&=pos[t][u]^pos[t][v];
                if(!d[t])return false;
            }
        }
    }
    for(int t=0;t<5;t++){
        B m=adj[u]&incident[t];
        int count=popcount(m);
        int cap=2-((c[u/4].axes>>t)&1);
        if(count<=cap)continue;
        if(count>2*cap)return false;
        // Each of the two signs may contain at most cap neighbours.
        B zero=d[t],one=0,two=0;
        for(;m;){
            B p=pos[t][take(m)];
            two=(two&~p)|(one&p);
            one=(one&~p)|(zero&p);
            zero&=~p;
        }
        d[t]=cap==1?one:(count==3?one|two:two);
        if(!d[t])return false;
    }
    return true;
}
void place(int k,int x,D d){
    guard();
    if(k==n){
        num.charged++;
        for(int u=4*n;u<40;u++)if(!filter(u,d))return;
        signs(d,31);return;
    }
    int e=orderR[k],l=4*e;
    if(x==4){
        for(int u=l;u<l+4;u++)if(!filter(u,d))return;
        for(int a=0;a<k;a++){
            int f=orderR[a],common=c[e].axes&c[f].axes;
            if(!common){
                if(!fifth(e,f,countr_zero(unsigned(31^c[e].axes^c[f].axes)),d))return;
            }else{
                // Incident rooks have a common near witness iff the
                // labelled sites have the same sign on that axis.
                int t=countr_zero(unsigned(common));
                for(int u=l;u<l+4;u++)for(int v=4*f;v<4*f+4;v++){
                    int r=residual(u,v);
                    if(r<0)return;
                    if(!r){d[t]&=pos[t][u]^pos[t][v];if(!d[t])return;}
                }
            }
        }
        place(k+1,0,d);return;
    }
    // Every disjoint missing cell's colour x must choose a single
    // endpoint in e, but repetitions of an endpoint ARE allowed.
    int len=0;array<int,3> ends{};
    for(int v=l;v<l+4;v++)for(int j=0;j<need[v][x];j++)ends[len++]=v;
    assert(len==int(misses[e].size()));
    do{
        int j=0;
        for(;j<len;j++){
            int u=4*misses[e][j]+x,v=ends[j];
            if(!need[u][v%4])break;
            charge(u,v,-1);
        }
        if(j==len)place(k,x+1,d);
        while(j){--j;charge(4*misses[e][j]+x,ends[j],1);}
    }while(next_permutation(ends.begin(),ends.begin()+len));
}

int matchTo[10][10][4];
bool minimal(){
    // Compare pullbacks by the full shape stabilizer and all eight
    // opposite-preserving colour permutations.
    for(auto& s:sym){
        int cmp=0;
        auto& a=s.cell; auto& p=s.col;
        P inv;
        for(int i=0;i<4;i++)inv[p[i]]=i;
        for(int i=0;i<n && !cmp;i++)
            cmp=opp[i]-inv[p[0]^opp[a[i]]];
        if(!cmp){
            for(auto [e,f,t]:links){
                for(int i=0;i<4;i++){
                    cmp=matchTo[e][f][i]-inv[matchTo[a[e]][a[f]][p[i]]];
                    if(cmp)break;
                }
                if(cmp)break;
            }
        }
        if(cmp>0)return false;
    }
    return true;
}
void after_rooks(){
    num.assignments++;
    if(!minimal())return;
    num.reps++;
    D d;
    copy(base,base+5,d.begin());
    for(int i=0;i<n;i++){
        int u=4*i;
        for(int t:{c[i].i,c[i].j})d[t]&=pos[t][u]^pos[t][u+opp[i]];
    }
    place(0,0,d);
}
void activate(int e,int o,int delta){
    opp[e]=delta<0?o:0;
    for(int i=0;i<4;i++)for(int j=0;j<i;j++)
        if((i^j)!=o)charge(4*e+i,4*e+j,delta);
}
vector<P> valid[4][4];
void domains(){
    P p={0,1,2,3};
    do{
        permutations.push_back(p);
        P inv;
        for(int i=0;i<4;i++)inv[p[i]]=i;
        for(int a=1;a<=3;a++)for(int b=1;b<=3;b++){
            bool ok=true;
            for(int i=0;i<4;i++){
                int d=i^p[i];
                if(d>1 && (d!=a || d!=b))ok=false;
                // When i moved, same-colour sites already share a
                // corner. Both square-side witnesses would overflow.
                if(d && d!=b && (i^inv[i])!=a)ok=false;
            }
            // On a disjoint pair of passive squares, 0 and a must
            // become adjacent, else the entire opposite partition survives.
            if(ok && (p[0]^p[a])!=b)valid[a][b].push_back(p);
        }
    }while(next_permutation(p.begin(),p.end()));
}
void rooks(int depth){
    if(depth==int(links.size())){
        for(int i=0;i<n;i++)if(!opp[i]){
            for(int o:{2,3}){activate(i,o,-1);rooks(depth);activate(i,o,1);}
            return;
        }
        after_rooks();return;
    }
    auto [e,f,t]=links[depth];
    for(int i:{e,f})if(!opp[i]){
        for(int o:{2,3}){activate(i,o,-1);rooks(depth);activate(i,o,1);}
        return;
    }
    for(auto &p:valid[opp[e]][opp[f]]){
        bool ok=true;
        for(int i=0;i<4;i++)if(!need[4*e+i][p[i]]||!need[4*f+p[i]][i])ok=false;
        if(!ok)continue;
        for(int i=0;i<4;i++){
            charge(4*e+i,4*f+p[i],-1);
            matchTo[e][f][i]=p[i];matchTo[f][e][p[i]]=i;
        }
        rooks(depth+1);
        for(int i=0;i<4;i++)charge(4*e+i,4*f+p[i],1);
    }
}
using Ax=array<int,5>;
void process(int mask,const vector<Ax>& group){
    num={};n=10-popcount(unsigned(mask));links.clear();sym.clear();
    int at=0;
    for(int b=0;b<=1;b++){
        int k=0;
        for(int i=1;i<5;i++)for(int j=0;j<i;j++,k++)if((mask>>k&1)==b){
            c[at]={j,i,(1<<j)|(1<<i)};
            idx[i][j]=idx[j][i]=at++;
        }
    }
    for(auto &a:group)for(auto &p:permutations)if((p[0]^p[1])==1){
        Sym s;s.col=p;
        for(int i=0;i<10;i++)s.cell[i]=idx[a[c[i].i]][a[c[i].j]];
        sym.push_back(s);
    }
    for(int i=0;i<n;i++){
        misses[i].clear();
        for(int j=i+1;j<10;j++)if(!(c[i].axes&c[j].axes)){
            if(j<n)links.push_back({i,j,countr_zero(unsigned(31^c[i].axes^c[j].axes))});
            else misses[i].push_back(j);
        }
    }
    auto bydegree=[](int a,int b){return misses[a].size()<misses[b].size();};
    iota(orderR,orderR+n,0);stable_sort(orderR,orderR+n,bydegree);
    sort(links.begin(),links.end(),[](Link a,Link b){
        return misses[a.e].size()+misses[a.f].size()<misses[b.e].size()+misses[b.f].size();
    });
    for(int u=0;u<40;u++){
        adj[u]=bit(40+u%4);
        for(int j=0;j<4;j++)need[u][j]=1+((u%4^j)==1);
    }
    catalogs();rooks(0);
    printf("{\"missing\":[");
    for(int i=n;i<10;i++)printf("%s\"%d%d\"",i==n?"":",",c[i].i,c[i].j);
    printf("],\"axis_symmetries\":%zu,\"labelled_rooks\":%lld,\"representatives\":%lld,"
           "\"charged_after_domain_pruning\":%lld,\"sign_grids\":%lld,\"entered_fill\":%lld,"
           "\"completed_after_incremental_checks\":%lld,\"survivors\":0}",
           group.size(),num.assignments,num.reps,num.charged,num.grids,num.fill,num.leaves);
    fflush(stdout);
    fprintf(stderr,"mask=%d reps=%lld charged=%lld grids=%lld fill=%lld\n",
            mask,num.reps,num.charged,num.grids,num.fill);
}
int indexOf(int i,int j){return i>j?i*(i-1)/2+j:j*(j-1)/2+i;}
int main(){
    origin=Timer::now();
    domains();
    int shapes=0;
    printf("{\"job\":\"MATH-DAY16 r1\",\"shapes\":[\n");
    auto arc=[](int i,int j){return 1u<<indexOf(i,j);};
    // 012 is the triangle, 03 the first pendant edge. The endpoint
    // of the final 4-edge selects tail, distinct leaves, same leaves.
    for(int y:{3,1,0}){
        unsigned m=arc(0,1)|arc(1,2)|arc(2,0)|arc(0,3)|arc(y,4);
        Ax a={0,1,2,3,4};vector<Ax> group;
        do{
            unsigned b=0;
            for(int i=1;i<5;i++)for(int j=0;j<i;j++)if(m>>indexOf(i,j)&1)b|=1u<<indexOf(a[i],a[j]);
            if(b==m)group.push_back(a);
        }while(next_permutation(a.begin(),a.end()));
        assert(group.size()==(y==0?4:2));
        if(shapes++)printf(",\n");
        process(m,group);
        fprintf(stderr,"shape y=%d completed at %.6f seconds\n",y,elapsed());
    }
    assert(shapes==3);
    if(elapsed()>=235)return 3;
    puts("\n],\"complete\":true}");
}
