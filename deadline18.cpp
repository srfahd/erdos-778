// Failure of independent reductions to W10 through Bob's third reply.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <string>
using namespace std;
struct Edge { int a, b; };
int first(unsigned set) { return __builtin_ctz(set); }
using Count = unsigned long long;
struct Board {
  Edge played[24];
  unsigned adj[18]{};
  int score[18]{};
  int turns=0, touched=0;
  void add(int i, int j) {
    assert(i<j && j<18 && !(adj[i]>>j&1));
    int sign = (turns%2 ? -1 : 1);
    score[i]+=sign; score[j]+=sign;
    adj[i]|=1u<<j; adj[j]|=1u<<i;
    played[turns++]={i,j};
    touched=max(touched,j+1);
  }
  explicit Board(string s) {
    for(int k=0;k<int(s.size());k+=2) {
      auto label=[](char x){return x=='A' ? 10 : x-'0';};
      int a=label(s[k]), b=label(s[k+1]); add(min(a,b),max(a,b));
    }
  }
};
struct Search {
  Count positions[6]{}, tests[6]{};
  int stage, maxstage;
  int coordinate[18], slack[22], degree[18];
  Edge pairs[4], odd[32];
  int size;
  const Board *current;

  // After even multiplicities have been canceled, Alice opens any
  // odd type. Bob must restore feasibility with a different odd type.
  bool can_bound(unsigned moves) {
    if (!moves) return true;
    for(unsigned u=moves;u;u&=u-1) {
      int i=first(u);
      auto [a,b]=odd[i];
      if (!slack[a] && !slack[b]) return false;
    }
    for(unsigned u=moves;u;u&=u-1) {
      int i=first(u);
      auto [a,b]=odd[i];
      --slack[a]; --slack[b];
      bool ok=false;
      unsigned rest=moves^(1u<<i);
      for(unsigned v=rest;v&&!ok;v&=v-1) {
        int j=first(v);
        auto [c,d]=odd[j];
        ++slack[c]; ++slack[d];
        ok=slack[a]>=0 && slack[b]>=0 && can_bound(rest^(1u<<j));
        --slack[c]; --slack[d];
      }
      ++slack[a]; ++slack[b];
      if (!ok) return false;
    }
    return true;
  }

  // Every played core edge must be absent in W. Assign the remaining
  // missing edges from among the free core edges, on the exterior side.
  void assign(unsigned core, int more, int low) {
    bool adjacent=false;
    int needed=0;
    for(unsigned m=core;m;m&=m-1) {
      int i=first(m);
      slack[i]=degree[i]-current->score[i];
      if (slack[i] < -more) return;
      needed+=max(0,-slack[i]);
      adjacent |= degree[i]>=2;
    }
    if (needed>2*more) return;
    if (!more) {
      if (!adjacent) return;
      ++tests[stage];
      assert(size<32 && size%2==0);
      if (can_bound((1u<<size)-1)) {
        fprintf(stderr,"unexpected reduction at stage %d\n",stage);
        exit(1);
      }
      return;
    }
    for(unsigned x=core;x;x&=x-1) {
      int a=first(x);
      for(unsigned y=(x&(x-1))&~current->adj[a];y;y&=y-1) {
        int b=first(y);
        if (a*18+b<low) continue;
        ++degree[a]; ++degree[b];
        odd[size++]={a,b};
        assign(core,more-1,a*18+b+1);
        --size;
        --degree[a]; --degree[b];
      }
    }
  }

  void check(unsigned removed) {
    constexpr unsigned vertices=(1u<<18)-1;
    unsigned core=vertices^removed;
    int left=2+current->turns%2;
    for(unsigned x=core;x;x&=x-1) {
      int i=first(x);
      left-=__builtin_popcount(current->adj[i]&core&((1u<<i)-1));
      if (left<0) return;
      degree[i]=__builtin_popcount(current->adj[i]&core);
    }
    // Before the opening only the four internal types were odd.
    unsigned oddmask[4];
    for(int i=0;i<4;i++) {
      auto [a,b]=pairs[i];
      coordinate[a]=coordinate[b]=18+i;
      oddmask[i]=1u<<(18+i);
      slack[18+i]=-current->score[a]-current->score[b];
    }
    for(int i=0;i<current->turns;i++) {
      auto [x,y]=current->played[i];
      int a=coordinate[x], b=coordinate[y];
      if(a<b)swap(a,b);
      if (a>=18) oddmask[a-18]^=1u<<b;
    }
    size=0;
    for(int i=0;i<4;i++) {
      auto [a,b]=pairs[i];
      coordinate[a]=a; coordinate[b]=b;
      for(unsigned s=oddmask[i];s;s&=s-1) odd[size++]={18+i,first(s)};
    }
    assign(core,left,0);
  }

  // Order the pairs by their smaller label. New partners taken among
  // untouched labels are interchangeable.
  void pairings(int k, unsigned remaining, int next, int budget, unsigned removed) {
    if (k==4) { check(removed); return; }
    while(remaining) {
      int a=first(remaining); remaining&=remaining-1;
      for(unsigned q=remaining;q;q&=q-1) {
        int b=first(q);
        int cost=-current->score[a]-current->score[b];
        if (cost<0 || cost>budget || (!cost && !(current->adj[a]>>b&1))) continue;
        pairs[k]={a,b};
        pairings(k+1,remaining^(1u<<b),next,budget-cost,removed|(1u<<a)|(1u<<b));
      }
      int cost=-current->score[a];
      if (next<18 && cost>0 && cost<=budget) {
        pairs[k]={a,next};
        pairings(k+1,remaining,next+1,budget-cost,removed|(1u<<a)|(1u<<next));
      }
    }
  }

  void visit(const Board &b, int depth=0) {
    current=&b; stage=depth;
    ++positions[depth];
    pairings(0,(1u<<b.touched)-1,b.touched,4,0);
    if(depth==maxstage) return;
    if (b.turns%2==0) {
      // Two new labels when possible. The only other case is at
      // stage 3, with one untouched label.
      Board z=b;
      assert(b.touched<=17);
      int a=min(16,b.touched);
      z.add(a,a+1);
      visit(z,depth+1);
    } else {
      for(int a=0;a<18&&a<=b.touched;a++)
        for(int j=a+1;j<18&&j<=max(a+1,b.touched);j++)
          if (!(b.adj[a]>>j&1)) {
            Board z=b; z.add(a,j);
            visit(z,depth+1);
          }
    }
  }
  Search(int depth):maxstage(depth) {
    for (int i=0;i<18;i++) coordinate[i]=i;
  }
};
int main(int argc, char **argv) {
  int limit=argc==1?5:atoi(argv[1]);
  if (limit<0||limit>5) return 2;
  for(string last:{"89","9A"}) {
    Search t(limit);
    t.visit(Board("0102131403231545461617571812"+last));
    for (int i=0;i<=limit;i++)
      printf("%s stage %d positions %llu tests %llu\n",last.c_str(),i,t.positions[i],t.tests[i]);
    fflush(stdout);
  }
}
