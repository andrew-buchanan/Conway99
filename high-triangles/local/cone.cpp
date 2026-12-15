// Five passive axes around one actual grid. C++20, no input data.
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <chrono>
#include <iostream>
#include <set>
#include <vector>
using namespace std;
using U=unsigned long long;
constexpr U B(int i){return 1ULL<<i;}
// Cell j contains 4*j+x for x=0..3. col is one site in each cell.
constexpr U col(int i){return 0x1111111111ULL<<(i%4);}
constexpr U cell(int j){return 15ULL<<(4*j);}
#define EACH(i,M) for(U bits_##i=(M),i;bits_##i&&((i=countr_zero(bits_##i)),true);bits_##i&=bits_##i-1)
using P=array<int,4>;
using State=array<P,10>;
vector<P> perms;
int inverse[24],opp[8][3],conj[8][24],m;
int axis[10],nb[10][3],indexof[32],pos[10][10];
U sites[5];
State choice;
struct Relabel{int target[10],slot[10][3];};
vector<Relabel> sym;
long long labelled,reps,transfers,signedsets,finished,ticks;
auto start=chrono::steady_clock::now();
double elapsed(){return chrono::duration<double>(chrono::steady_clock::now()-start).count();}
void guard(){if((++ticks&65535)==0 && elapsed()>158){cerr<<"INCOMPLETE "<<reps<<" "<<transfers<<" "<<signedsets<<endl;exit(2);}}
int id(P p){int j=find(perms.begin(),perms.end(),p)-perms.begin();assert(j<24);return j;}
void init(){
 P p{0,1,2,3};
 do{perms.push_back(p);}while(next_permutation(p.begin(),p.end()));
 int a=0;
 for(int i=0;i<24;i++){
  P q=perms[i],r;
  for(int x=0;x<4;x++)r[q[x]]=x;
  inverse[i]=id(r);
  if((q[0]^q[1])!=1)continue;
  for(int c=0;c<3;c++)opp[a][c]=(q[0]^q[c+1])-1;
  for(int j=0;j<24;j++){
   for(int x=0;x<4;x++)r[q[x]]=q[perms[j][x]];
   conj[a][j]=id(r);
  }
  a++;
 }
 assert(a==8);
}
// Generate images by pulling a later label back to its original position.
bool minimal(){
 for(auto &morph:sym)for(int h=0;h<8;h++){
  for(int i=m;i<10;i++){
   auto &v=choice[morph.target[i]];
   int cmp=opp[h][v[0]]-choice[i][0];
   for(int j=0;j<3&&!cmp;j++){
    int k=v[1+morph.slot[i][j]];
    cmp=(k<0?-1:conj[h][k])-choice[i][1+j];
   }
   if(cmp<0)return false;
   if(cmp>0)break;
  }
 }
 return true;
}
using Graph=array<U,54>;
Graph A;
// The four central vertices are 40..43. Passive signed neighbours are 44..53.
int room(int i,int j){return 2-int((A[i]>>j)&1)-popcount(A[i]&A[j]);}
void link2(int x,int y){A[x]|=B(y);A[y]|=B(x);}
void unlink2(int x,int y){A[x]^=B(y);A[y]^=B(x);}
bool legal(int i,int j){
 if(room(i,j)<=0)return false;
 EACH(x,A[i])if(!room(x,j))return false;
 EACH(y,A[j])if(!room(y,i))return false;
 return true;
}
// A common outside neighbour has exactly one passive sign. Here room(i,t)
// counts outside neighbours in bin t. Sum pairwise minima by two bit planes.
bool compare_sites(int lo){
 U one[40]{},two[40]{};
 for(int i=lo;i<40;i++){
  for(int t=44;t<54;t++){
   int r=room(i,t);
   if(r>0)one[i]|=B(t);
   if(r==2)two[i]|=B(t);
  }
  for(int j=lo;j<i;j++){
   int r=room(i,j);
   if(r && (popcount(one[i]&one[j])+popcount(two[i]&two[j])<r))return false;
  }
 }
 return true;
}
// Unfilled degrees to each colour for a missing-cell site.
int deficit[40][4];
bool fill(int i,int c){
 guard();
 while(i<4*m && !deficit[i][c]){if(++c==4){i++;c=0;}}
 if(i==4*m){finished++;return compare_sites(0);}
 U avail=0;
 for(int j=c;j<4*m;j+=4)if(j>i && deficit[j][i%4] && legal(i,j))avail|=B(j);
 int d=deficit[i][c];
 if(popcount(avail)<d)return false;
 deficit[i][c]=0;
 EACH(j,avail){
  link2(i,j);deficit[j][i%4]--;
  if(d==1){
   if(fill(i,c))return true;
  }else{
   assert(d==2);
   EACH(k,avail&~(B(j+1)-1))if(legal(i,k)){
    link2(i,k);deficit[k][i%4]--;
    if(fill(i,c))return true;
    unlink2(i,k);deficit[k][i%4]++;
   }
  }
  unlink2(i,j);deficit[j][i%4]++;
 }
 deficit[i][c]=d;
 return false;
}
vector<U> halves[5],live[5];
int order[5];
bool signs(int step){
 guard();
 if(step==5){
  signedsets++;
  if(!compare_sites(4*m))return false;
  return fill(0,0);
 }
 int k=order[step],p=44+2*k;
 for(U h:live[k]){
  bool ok=true;
  for(int a=0;a<step;a++)if(popcount(h&A[44+2*order[a]])!=1){ok=false;break;}
  if(!ok)continue;
  link2(p,p+1);
  EACH(x,sites[k])link2(x,p+!(h&B(x)));
  if(signs(step+1))return true;
  EACH(x,sites[k])unlink2(x,p+!(h&B(x)));
  unlink2(p,p+1);
 }
 return false;
}
// For disjoint grid cells the only available passive sign is on the fifth axis.
// Two vertices needing two common neighbours must have identical sign margins
// there if each has two free places there.
struct Requirement{int x,y,r;};
vector<Requirement> req[5];
bool assign_signs(){
 transfers++;
 int est[5];
 for(int k=0;k<5;k++){order[k]=k;est[k]=int(halves[k].size())/(1+req[k].size());}
 sort(order,order+5,[&](int x,int y){return est[x]<est[y];});
 for(int k:order){
  live[k].clear();
  U z=sites[k],ban[40]{};
  EACH(i,z)EACH(j,z&(B(i)-1))if(!room(i,j))ban[i]|=B(j);
  for(U h:halves[k]){
   bool ok=true;
   for(auto [x,y,r]:req[k]){
    int s=popcount(A[x]&h),t=popcount(A[y]&h);
    if(4-max(s,t)-max(popcount(A[x]&(z^h)),popcount(A[y]&(z^h)))<r){ok=false;break;}
   }
   if(!ok)continue;
   EACH(x,z)if(ban[x]&(h&B(x)?h:z^h)){ok=false;break;}
   if(!ok)continue;
   for(int x=0;x<40;x++){
    int bound=2-int((z>>x)&1);
    if(popcount(A[x]&h)>bound || popcount(A[x]&(z^h))>bound){ok=false;break;}
   }
   if(ok)live[k].push_back(h);
  }
  if(live[k].empty())return false;
 }
 sort(order,order+5,[](int a,int b){return live[a].size()<live[b].size();});
 return signs(0);
}
struct Piece{int n,x[3]; vector<P> to;};
vector<Piece> moves;
bool transfer(int d){
 guard();
 if(d==int(moves.size()))return assign_signs();
 auto& part=moves[d];
 for(auto& p:part.to){
  int j=0;
  for(;j<part.n;j++){
   int x=part.x[j],y=p[j];
   if(!deficit[x][y%4] || !legal(x,y))break;
   deficit[x][y%4]--;link2(x,y);
  }
  if(j==part.n && transfer(d+1))return true;
  while(j){j--;int x=part.x[j],y=p[j];deficit[x][y%4]++;unlink2(x,y);}
 }
 return false;
}
void half(int k,U z,U h){
 if(!z){
  for(int c=0;c<4;c++)if(popcount(h&col(c))!=2)return;
  halves[k].push_back(h);return;
 }
 int t=countr_zero(z)/4;
 for(int b:{3,5,6,9,10,12}){
  if(!h && !(b&1))continue;
  // A signed half of a square is a side. Split 0 from its opposite.
  if(t>=m && ((b>>(choice[t][0]+1))&1)==(b&1))continue;
  half(k,z^cell(t),h|(U(b)<<(4*t)));
 }
}
bool process(){
 A.fill(0);moves.clear();
 for(int k=0;k<5;k++){halves[k].clear();half(k,sites[k],0);req[k].clear();}
 for(int x=0;x<40;x++){
  link2(x,40+x%4);
  for(int c=0;c<4;c++)deficit[x][c]=1+(c==(x%4^1));
 }
 for(int i=m;i<10;i++){
  int op=choice[i][0]+1;
  for(int x=0;x<4;x++)for(int y=0;y<x;y++)if((x^y)!=op)link2(i*4+x,i*4+y);
  for(int k=0;k<3;k++){
   int j=nb[i][k];
   if(j>i)for(int c=0;c<4;c++)link2(4*i+c,4*j+perms[choice[i][1+k]][c]);
  }
 }
 for(int i=m;i<10;i++)for(int x=0;x<4;x++){
  Piece b{};P dst{};int u=0;
  for(int j:nb[i])if(j<m)b.x[b.n++]=4*j+x;
  if(!b.n)continue;
  for(int y=0;y<4;y++){
   int v=4*i+y;
   int count=1+(y==(x^1))-popcount(A[v]&col(x));
   assert(count>=0);
   while(count-->0){assert(u<3);dst[u++]=v;}
  }
  assert(u==b.n);
  do{b.to.push_back(dst);}while(next_permutation(dst.begin(),dst.begin()+u));
  moves.push_back(b);
 }
 sort(moves.begin(),moves.end(),[](const Piece& a,const Piece& b){return a.to.size()<b.to.size();});
 for(int i=0;i<44;i++)for(int j=0;j<i;j++)if(room(i,j)<0)return false;
 // No missing cell is disjoint from two disjoint pairs on five axes.
 // Thus this pair's common-neighbour count already has its final value.
 for(int i=m;i<10;i++)for(int j:nb[i])if(j>i){
  int k=countr_zero(unsigned(31^axis[i]^axis[j]));
  for(int x=4*i;x<4*i+4;x++)for(int y=4*j;y<4*j+4;y++)if(room(x,y))
   req[k].push_back({x,y,room(x,y)});
 }
 return transfer(0);
}
vector<P> dom[10];
bool enumerate(int left){
 guard();
 if(!left){
  labelled++;
  if(!minimal())return false;
  reps++;
  if(!process())return false;
  cout<<"survivor "<<reps<<endl;
  return true;
 }
 int best=-1,score=-1;
 EACH(i,left){
  int s=0;
  for(int j:nb[i])if(j>=m && !(left&B(j)))s++;
  if(s>score){score=s;best=i;}
 }
 for(auto st:dom[best]){
  bool ok=true;
  for(int k=0;k<3;k++){
   int j=nb[best][k];
   if(j>=m && !(left&B(j)) && choice[j][1+pos[j][best]]!=inverse[st[k+1]]){ok=false;break;}
  }
  if(!ok)continue;
  choice[best]=st;
  if(enumerate(left^B(best)))return true;
 }
 return false;
}
void shape(string name,vector<int> missing){
 labelled=reps=transfers=signedsets=finished=0;
 m=missing.size();
 vector<int> cells;
 for(int e:missing)cells.push_back(B(e/10)|B(e%10));
 for(int i=0;i<5;i++)for(int j=i+1;j<5;j++){
  int z=B(i)|B(j);
  if(find(cells.begin(),cells.end(),z)==cells.end())cells.push_back(z);
 }
 assert(cells.size()==10);
 fill_n(sites,5,0ULL);
 for(int i=0;i<10;i++){
  axis[i]=cells[i];indexof[axis[i]]=i;
  EACH(k,axis[i])sites[k]|=cell(i);
  int k=0;
  for(int j=0;j<10;j++)if(!(cells[i]&cells[j])){pos[i][j]=k;nb[i][k++]=j;}
  assert(k==3);
 }
 sym.clear();
 array<int,5> a{0,1,2,3,4};
 do{
  Relabel g{}; bool ok=true;
  for(int i=0;i<10;i++){
   int z=0;EACH(k,axis[i])z|=B(a[k]);
   g.target[i]=indexof[z];
   if((i<m)!=(g.target[i]<m))ok=false;
  }
  if(!ok)continue;
  for(int i=0;i<10;i++)for(int l=0;l<3;l++)
   g.slot[i][l]=pos[g.target[i]][g.target[nb[i][l]]];
  sym.push_back(g);
 }while(next_permutation(a.begin(),a.end()));
 for(int i=m;i<10;i++){
  set<P> d;
  for(int c=0;c<3;c++)for(int u=0;u<24;u++)for(int v=0;v<24;v++)for(int w=0;w<24;w++){
   bool ok=true;
   for(int x=0;x<4;x++){
    array<int,4> row{};row[x]++;row[x^1]++;row[x^(c+1)]++;
    if(--row[perms[u][x]]<0||--row[perms[v][x]]<0||--row[perms[w][x]]<0){ok=false;break;}
   }
   if(ok)d.insert({c,nb[i][0]<m?-1:u,nb[i][1]<m?-1:v,nb[i][2]<m?-1:w});
  }
  dom[i].assign(d.begin(),d.end());
 }
 cout<<name<<" "<<flush;
 if(enumerate(1024-(1<<m)))exit(1);
 assert(labelled>0 && reps>0);
 cout<<labelled<<" "<<reps<<" "<<transfers<<" "<<signedsets<<" "<<finished<<" "<<elapsed()<<endl;
}
int main(){
 init();
 cout<<"shape labelled representatives maps signings full cumulative_seconds"<<endl;
 shape("zero",{});
 shape("one",{1});
 shape("disjoint",{1,23});
 shape("intersect",{1,2});
 shape("p3_edge",{1,12,34});
 shape("path3",{1,12,23});
 shape("star",{1,2,3});
 shape("triangle",{1,2,12});
 shape("triangle_edge",{1,12,2,34});
 shape("path",{1,12,23,34});
 shape("fork",{1,2,3,34});
 shape("paw",{1,2,12,3});
 cout<<"COMPLETE no survivors"<<endl;
}
