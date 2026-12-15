// Independent repeated-counting test, December 16 2026.
// C++20. No inputs. No assertions compiled out. All cases generated here.
#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <map>
#include <set>
#include <thread>
#include <vector>

using namespace std;
using Clock = chrono::steady_clock;
const auto deadline = Clock::now() + chrono::seconds(215);
void ensure(bool ok){ if(!ok) abort(); }
void budget(){
    if(Clock::now()>=deadline){
        fprintf(stderr,"INCOMPLETE: wall limit\n");
        _Exit(3);
    }
}
using M = uint64_t;
constexpr int n=38;
constexpr M bit(int x){return M(1)<<x;}
constexpr M all=bit(n)-1;
int take(M& x){int a=countr_zero(x); x&=x-1; return a;}
using Perm=array<int,4>;
using Key=array<Perm,2>;
vector<Perm> perms;
vector<Key> representatives(){
    Perm p{0,1,2,3};
    do { perms.push_back(p); } while(next_permutation(p.begin(),p.end()));
    set<Key> seen;
    vector<Key> keys;
    map<int,int> frequencies;
    for(auto a:perms) for(auto b:perms){
        Key k{a,b};
        if(seen.contains(k)) continue;
        keys.push_back(k);
        int count=0;
        // Both interfaces directed P to Q. Swapping both sides and partners
        // inverts both maps, leaving their order unchanged.
        for(int op=0;op<8;op++){
            Key r{};
            for(int i=0;i<2;i++)for(int u=0;u<4;u++){
                int x=u^(op&1), y=k[i][u]^(op&1);
                if(op&2) swap(x,y);
                r[i^(op>>2)][x]=y;
            }
            count+=seen.insert(r).second;
        }
        frequencies[count]++;
    }
    ensure(seen.size()==576 && frequencies==map<int,int>{{1,6},{2,25},{4,42},{8,44}});
    return keys;
}

using Graph=array<M,n>;
using Grid=array<int,9>;
array<Grid,6> grid;
M gridmask[6], through[n];
int anchor(int side){return 5+2*side;}
int corner(int side,int i,int j){return 9+8*side+4*i+j;}
int fresh(int side){return 28+5*side;}
void edge(Graph& g,int x,int y){g[x]|=bit(y);g[y]|=bit(x);}
void rook(Graph& g,const Grid& h){
    for(int i=0;i<9;i++)for(int j=0;j<i;j++)
        if(i/3==j/3 || i%3==j%3) edge(g,h[i],h[j]);
}
int size_of(const Graph& g){
    int d=0;
    for(M x:g)d+=popcount(x);
    return d/2;
}
Graph common{};
vector<Graph> extras[2];
void prepare(){
    for(int s=0;s<2;s++){
        int p=anchor(s), r=fresh(s);
        grid[s]={25,26,27,p,r,r+1,r+2,r+3,r+4};
        for(int i=0;i<2;i++){
            int a=1+2*i, f=corner(s,i,0);
            grid[2+2*s+i]={0,a,a+1,p,f,f+1,p+1,f+2,f+3};
            rook(common,grid[2+2*s+i]);
        }
    }
    for(int j=0;j<6;j++){
        for(int x:grid[j])gridmask[j]|=bit(x);
        for(int x:grid[j])through[x]|=gridmask[j];
    }
    edge(common,25,26);edge(common,26,27);edge(common,27,25);
    for(int i=0;i<2;i++){
        edge(common,25,anchor(i));
        edge(common,26,1+2*i);edge(common,27,2+2*i);
    }
    ensure(size_of(common)==69);
    for(int s=0;s<2;s++){
        int r=fresh(s);
        Graph fixed{};
        rook(fixed,grid[s]);
        for(int v:grid[s]) fixed[v]&=~common[v];
        ensure(size_of(fixed)==14);
        for(int m=0;m<4;m++)for(int omit=0;omit<5;omit++)
        for(auto a:perms)for(auto b:perms){
            auto g=fixed;
            for(int i=0;i<2;i++)for(int j=0;j<2;j++)
                edge(g,r+3+j,corner(s,i,2+(j^((m>>i)&1))));
            edge(g,r+omit,anchor(1-s)+1);
            for(int j=0;j<4;j++){
                int x=r+j+(j>=omit);
                edge(g,x,corner(1-s,0,a[j]));
                edge(g,x,corner(1-s,1,b[j]));
            }
            ensure(size_of(g)==27);
            extras[s].push_back(g);
        }
        auto& v=extras[s];
        sort(v.begin(),v.end());
        ensure(v.size()==11520 && adjacent_find(v.begin(),v.end())==v.end());
    }
}

Graph join(const Graph& a,const Graph& b){
    Graph g;
    for(int i=0;i<n;i++)g[i]=a[i]|b[i];
    return g;
}
bool viable(const Graph& g){
    for(int i=n-1;i>=0;i--){
        if(popcount(g[i])>14)return false;
        for(int j=0;j<i;j++)
            if(popcount(g[i]&g[j])+int((g[i]>>j)&1)>2)return false;
    }
    return true;
}

// A point i has its own weighted demand graph. Co[j] includes j and all
// other demands that could be met by the same outside neighbour of i.
struct Test {
    M closed[n], need[n], twice[n], co[n];
    int room[n];
    vector<M> rows,tight;
    vector<unsigned> incidences[n];

    // Covered grids removed implicitly by forbidding all their vertices.
    // one and two record points covered at least once and twice by the
    // CLOSED neighbourhoods of chosen marks.
    void generate(int j,M eligible,M chosen,M one,M two){
        while(j<6 && (gridmask[j]&chosen)) j++;
        if(j==6){
            unsigned id=rows.size();
            rows.push_back(chosen);
            while(chosen) incidences[take(chosen)].push_back(id);
            return;
        }
        M choices=gridmask[j]&eligible;
        while(choices){
            int u=take(choices);
            if(two&closed[u]) continue;
            generate(j+1,eligible&need[u]&~through[u],chosen|bit(u),
                     one|closed[u],two|(one&closed[u]));
        }
    }

    // Branches cover every maximal incompatible list. Upon choosing a
    // pivot, any maximal extension must include one point of its closed
    // co-supply neighbourhood (otherwise the pivot can be added).
    bool excess(M left,M list,int remaining,M doubles){
        if(remaining<=0){
            if(remaining<0 || left)return true;
            tight.push_back(list);
            return false;
        }
        if(popcount(left)+popcount(left&doubles)<remaining)return false;
        int pivot=countr_zero(left);
        M candidates=co[pivot]&left;
        while(candidates){
            int v=take(candidates);
            if(excess(left&~co[v],list|bit(v),remaining-1-int((doubles>>v)&1),doubles))
                return true;
            left^=bit(v);
        }
        return false;
    }

    int reject(const Graph& g){
        rows.clear();
        int sum=0;
        for(int i=0;i<n;i++){
            closed[i]=g[i]|bit(i);
            room[i]=14-popcount(g[i]);
            sum+=room[i];
            incidences[i].clear();
            need[i]=twice[i]=0;
            for(int j=0;j<i;j++){
                int h=popcount(g[i]&g[j])+int((g[i]>>j)&1);
                if(h>2 || room[i]<0)return -1;
                if(h<2){need[i]|=bit(j); need[j]|=bit(i);}
                if(!h){twice[i]|=bit(j); twice[j]|=bit(i);}
            }
        }
        ensure(sum==270);
        generate(0,all,0,0,0);
        for(int pass=1;;pass++){
            bool changed=false;
            for(int step=0;step<n;step++){
                // T, new vertices, b, axes, corners. Alternate direction.
                int i=(25+((pass&1)?step:n-1-step))%n;
                fill_n(co,n,M(0));
                for(unsigned id:incidences[i]){
                    M row=rows[id], other=row&~bit(i);
                    while(other)co[take(other)]|=row;
                }
                M d=need[i];
                while(d){int j=take(d);co[j]|=bit(j);}
                tight.clear();
                if(excess(need[i],0,room[i],twice[i]))return pass;
                for(unsigned id:incidences[i]){
                    M row=rows[id];
                    if(!row)continue;
                    for(M list:tight)if(!(row&list)){
                        rows[id]=0;
                        changed=true;
                        break;
                    }
                }
            }
            if(!changed)return 0;
        }
    }
};

struct Record {
    int viableSides[2]{};
    int cores=0;
    map<int,int> histogram;
};
Record run(Key k,Test& t){
    Record out;
    auto base=common;
    for(int i=0;i<2;i++)for(int j=0;j<4;j++)
        edge(base,corner(0,i,j),corner(1,1-i,k[i][j]));
    ensure(size_of(base)==77);
    vector<Graph> sides[2];
    for(int s=0;s<2;s++){
        for(auto& extra:extras[s]){
            auto g=join(base,extra);
            if(viable(g))sides[s].push_back(g);
        }
        out.viableSides[s]=int(sides[s].size());
    }
    for(auto& a:sides[0]){
        budget();
        for(auto& b:sides[1]){
            int pass=t.reject(join(a,b));
            if(pass<0)continue;
            out.cores++;
            out.histogram[pass]++;
        }
    }
    return out;
}
int main(){
    auto start=Clock::now();
    vector<Key> keys=representatives();
    prepare();
    vector<Record> records(keys.size());
    atomic<unsigned> next=0;
    auto worker=[&]{
        Test t;
        while(true){
            unsigned i=next++;
            if(i>=keys.size())return;
            budget();
            auto r=run(keys[i],t);
            records[i]=r;
            fprintf(stderr,"base %u sides %d %d cores %d elapsed %.3f\n",i,
                    r.viableSides[0],r.viableSides[1],r.cores,
                    chrono::duration<double>(Clock::now()-start).count());
        }
    };
    thread second(worker);
    worker();
    second.join();
    budget();
    map<int,int> total;
    int count=0;
    for(auto& r:records){
        count+=r.cores;
        for(auto [pass,m]:r.histogram)total[pass]+=m;
    }
    for(auto [pass,m]:total)printf("pass %d count %d\n",pass,m);
    printf("representatives %zu cores %d survivors %d elapsed %.3f\n",
           keys.size(),count,total[0],chrono::duration<double>(Clock::now()-start).count());
    return keys.size()==117 && count==919143 && !total[0]?0:1;
}
