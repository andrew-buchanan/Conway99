// Six-grid cores. Test saturation of mutually incompatible demands.
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <chrono>
#include <iostream>
#include <vector>
using namespace std;
using U=unsigned long long;
using Graph=array<U,38>;
constexpr U bit(int j){return 1ULL<<j;}
int low(U x){return countr_zero(x);}
#define EACH(i,m) for(U bits_##i=(m),i;bits_##i && ((i=low(bits_##i)),true);bits_##i&=bits_##i-1)
void edge(Graph& a,int i,int j){a[i]|=bit(j);a[j]|=bit(i);}
Graph fixedG{},A,demand,twice;
U grids[6],hit[38],avoid[38];
void grid(int k,array<int,9> g){
 for(int i=0;i<9;i++){
  grids[k]|=bit(g[i]);hit[g[i]]|=bit(k);
  for(int j=0;j<i;j++)if(i/3==j/3||i%3==j%3)edge(fixedG,g[i],g[j]);
 }
}
vector<array<int,4>> perms;
vector<Graph> side[2];
int farcell(int s,int i){return 9+8*s+4*i;}
void setup(){
 array<int,4> p{0,1,2,3};
 do{perms.push_back(p);}while(next_permutation(p.begin(),p.end()));
 for(int s:{0,1}){
  int l=28+5*s;
  for(int i:{0,1}){
   int a=farcell(s,i);
   grid(2*s+i,{0,1+2*i,2+2*i,5+2*s,a,a+1,6+2*s,a+2,a+3});
  }
  grid(4+s,{25,26,27,5+2*s,l,l+1,l+2,l+3,l+4});
  for(int f=0;f<4;f++)for(int k=0;k<5;k++)for(auto p:perms)for(auto q:perms){
   Graph a{};
   edge(a,l+k,8-2*s);
   for(int i:{0,1}){
    for(int t:{0,1})edge(a,l+3+t,farcell(s,i)+2+(t^((f>>i)&1)));
    for(int j=0;j<4;j++)edge(a,l+j+(j>=k),farcell(1-s,i)+(i?q:p)[j]);
   }
   side[s].push_back(a);
  }
 }
 for(int i:{0,1})for(int t:{0,1})edge(fixedG,1+2*i+t,26+t);
 for(int i=0;i<38;i++)EACH(g,hit[i])avoid[i]|=grids[g];
}
Graph join(Graph a,const Graph& b){for(int i=0;i<38;i++)a[i]|=b[i];return a;}
bool legal(const Graph& a){
 for(int i=0;i<38;i++){
  if(popcount(a[i])>14)return false;
  for(int j=0;j<i;j++)if(popcount(a[i]&a[j])+int((a[i]>>j)&1)>2)return false;
 }
 return true;
}
vector<U> options;
// once and two mark points seeing >=1, >=2 members of S.
void gen(U S,U left,U allowed,U once,U two){
 if(!left){assert(popcount(S)>=3);options.push_back(S);return;}
 EACH(j,grids[low(left)]&allowed){
  U a=A[j];
  if((a&two)||(bit(j)&two)||(a&S&once))continue;
  gen(S|bit(j),left&~hit[j],allowed&demand[j]&~avoid[j],once|a,two|(once&a));
 }
}
Graph compatible;
vector<U> tight;
U weight2;
int weight(U m){return popcount(m)+popcount(m&weight2);}
// If a list fills the budget, every real row at this point must hit it.
bool visit(U L,U d,int k){
 if(k<0)return false;
 if(!k){if(L)return false;tight.push_back(d);return true;}
 while(weight(L)>=k){
  int j=low(L); L&=L-1;
  if(!visit(L&~compatible[j],d|bit(j),k-1-int((weight2>>j)&1)))return false;
 }
 return true;
}
int rounds=0;
vector<int> at[38];
bool test(){
 demand.fill(0);twice.fill(0);
 for(int i=0;i<38;i++)for(int j=0;j<i;j++){
  int r=2-((A[i]>>j)&1)-popcount(A[i]&A[j]);
  if(r)edge(demand,i,j);
  if(r==2)edge(twice,i,j);
 }
 options.clear();gen(0,63,bit(38)-1,0,0);
 rounds=0;
 for(;;){
  rounds++;
  for(auto& a:at)a.clear();
  for(int k=0;k<int(options.size());k++)EACH(j,options[k])at[j].push_back(k);
  size_t old=options.size();
  for(int i:{5,7,6,8,31,32,36,37,9,10,13,14,17,18,21,22,11,12,15,16,19,20,23,24,0,1,2,3,4,25,26,27,28,29,30,33,34,35}){
   int budget=14-popcount(A[i]);
   compatible.fill(0);
   for(int k:at[i]){
    U S=options[k];
    EACH(j,S)compatible[j]|=S;
   }
   weight2=twice[i];tight.clear();
   if(!visit(demand[i],0,budget))return false;
   for(int k:at[i])if(options[k])for(U d:tight)if(!(options[k]&d)){options[k]=0;break;}
  }
  options.erase(remove(options.begin(),options.end(),0ULL),options.end());
  if(options.size()==old)return true;
 }
}
Graph base(int id){
 Graph b=fixedG;
 for(int i:{0,1})for(int j=0;j<4;j++)edge(b,farcell(0,i)+j,farcell(1,1-i)+perms[i?id%24:id/24][j]);
 return b;
}
// The interchangeable axis pairs and the simultaneous reversal of both
// partner lines generate swap, simultaneous inversion and xor-1 conjugation.
int image(int k,bool invert,int flip){
 auto p=perms[k],q=p;
 for(int i=0;i<4;i++){
  int x=i^flip;
  q[i]=(invert?int(find(p.begin(),p.end(),x)-p.begin()):p[x])^flip;
 }
 return int(find(perms.begin(),perms.end(),q)-perms.begin());
}
bool representative(int id){
 for(bool m:{false,true})for(int n:{0,1}){
  int i=image(id/24,m,n),j=image(id%24,m,n);
  if(min(i*24+j,j*24+i)<id)return false;
 }
 return true;
}
int scan(bool (*reject_if_false)()){
 auto start=chrono::steady_clock::now();
 auto elapsed=[&](){return chrono::duration<double>(chrono::steady_clock::now()-start).count();};
 setup();
 int checked=0,bases=0;
 array<int,100> histogram{};
 for(int id=0;id<576;id++)if(representative(id)){
  Graph B=base(id);
  vector<int> ok[2];
  for(int s:{0,1})for(int k=0;k<int(side[s].size());k++)if(legal(join(B,side[s][k])))ok[s].push_back(k);
  for(int l:ok[0]){
   if(elapsed()>85){cout<<"timeout "<<checked<<endl;return 2;}
   Graph L=join(B,side[0][l]);
   for(int h:ok[1]){
    A=join(L,side[1][h]);
    if(!legal(A))continue;
    checked++;
    if(reject_if_false()){
     cout<<"survivor "<<id<<" "<<l<<" "<<h<<" "<<checked<<" "<<rounds<<" "<<options.size()<<" "<<elapsed()<<endl;
     return 1;
    }
    histogram[min(rounds,99)]++;
   }
  }
  bases++;
  if(bases%10==0)cerr<<bases<<" "<<checked<<" "<<elapsed()<<endl;
 }
 cout<<"end "<<bases<<" "<<checked<<" "<<elapsed()<<endl;
 for(int i=0;i<100;i++)if(histogram[i])cout<<"pass "<<i<<" rejected "<<histogram[i]<<endl;
 return bases==117 && checked==919143 ? 0:3;
}
#ifndef GRID_TEST
int main(){return scan(test);}
#endif
