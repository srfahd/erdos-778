#define main parent_main
#include "replay15.cpp"
#undef main
#include <vector>
#include "fivestar_cases.h"

// Unroll the first four full rounds of the existing K401 transcript, retaining the
// positions checked there. The standard reader handles every continuation.
std::vector<Board> levels[6];
void visit(const Board &b, int depth) {
  Key h = b.key(true);
  if (done.count(h)) return;
  levels[depth].push_back(b);
  if (depth == 4) {
    b.verify();
    return;
  }
  int tag=readByte();
  if (tag!=254) {
    assert(std::ungetc(tag,source)==tag);
    --bytesRead;
    b.verify();
    return;
  }
  for (int i=0; i<10; ++i) {
    assert(!b.single(i));
    for (int j=0; j<i; ++j) if (b.freeMove(i,j)) {
      Board u = b;
      u.play(i,j,1);
      int move = readByte();
      assert(move / 10 > move % 10);
      u.play(move/10,move%10,-1);
      ++responses;
      visit(u,depth+1);
    }
  }
  done.insert(h);
}

bool same(const Board &a, const Board &b, int i, int *p, unsigned used) {
  if (i==10) return true;
  for (int j=0; j<10; ++j) {
    if ((used >> j & 1) || a.s[i]!=b.s[j] || countBits(a.a[i])!=countBits(b.a[j]))
      continue;
    bool ok = true;
    for (int k=0; k<i; ++k)
      if (a.freeMove(i,k)!=b.freeMove(j,p[k])) ok = false;
    p[i] = j;
    if (ok && same(a,b,i+1,p,used|(1u<<j))) return true;
  }
  return false;
}

using Bits = unsigned long long;
struct Move { int u,v; };
Move edgeList[45];
Bits edgeMask[10][10];
constexpr Bits all = (1ULL<<45)-1;
int population(Bits x) { return __builtin_popcountll(x); }
Bits lowest(Bits x) { return x & -x; }
void applyEdge(Board &b, Bits x, int sign) {
  assert(population(x)==1);
  auto [i,j] = edgeList[__builtin_ctzll(x)];
  b.play(i,j,sign);
}

// Small index for pruning. Every hit has to pass full isomorphism as well.
std::unordered_map<Bits,std::vector<Board>> indexAt[6];
Bits signatureOf(const Board &b) {
  Bits h=0;
  Bits c[10];
  for (int i=0; i<10; ++i) {
    Bits x=32+b.s[i]+64*countBits(b.a[i]);
    c[i]=x*x*x;
  }
  for (int i=0; i<10; ++i) {
    Bits x=11*c[i];
    for (unsigned m=b.a[i]; m; m&=m-1) x+=c[__builtin_ctz(m)];
    h+=x*x*x;
  }
  return h;
}

// Special case of the target test at threshold four. Use only the
// sufficient Hall condition, with no search after the commitment.
bool direct(const Board &z) {
  Board a=z;
  for (int i=0; i<10; ++i) {
    a.s[i]=4-z.s[i];
    if (a.s[i]<0) return false;
  }
  for (int i=0; i<10; ++i) if (z.s[i]<=-3) {
    if (z.s[i]<=-4) {
      Board b=a;
      b.s[i]=-4-z.s[i];
      if (b.pairs()) return true;
    }
    for (int j=0; j<10; ++j) if (j!=i) {
      int slack=-6-z.s[i]-z.s[j]-2*z.freeMove(i,j);
      if (slack<0) continue;
      Board b=a;
      b.s[i]=slack;
      if (b.freeMove(i,j)) b.flip(i,j);
      for (int v=0; v<10; ++v) if (b.a[j]>>v&1) b.flip(i,v);
      b.forget(j);
      if (b.pairs()) return true;
    }
  }
  return false;
}

bool checked(const Board &a, int depth) {
  int p[10];
  const auto &idx=indexAt[depth];
  auto hit=idx.find(signatureOf(a));
  if (hit!=idx.end()) for (const auto &b: hit->second)
    if (same(a,b,0,p,0)) return true;
  return false;
}

// Edge 01 is included among the red edges, even when the last
// red to be fed into a strategy is selected out of its actual order.
Board position(Bits red, Bits blue) {
  Board b(10);
  for (int i=0; i<10; ++i) {
    b.s[i]=i<4 ? 1 : -1;
    for (int j=0; j<i; ++j) b.flip(i,j);
  }
  for (;red;red&=red-1) applyEdge(b,lowest(red),1);
  for (;blue;blue&=blue-1) applyEdge(b,lowest(blue),-1);
  return b;
}

Bits options(Bits red, Bits blue, Bits except=0) {
  int level=population(blue)+1;
  assert(population(red)==level+1);
  Board a=position(red,blue);
  Bits out=0;
  for (Bits m=all&~(red|blue|except); m; m&=m-1) {
    Board b=a;
    applyEdge(b,lowest(m),-1);
    if (checked(b,level) || (level==4 && direct(b))) out|=lowest(m);
  }
  return out;
}

// With only the last two payments pending, a suitable fourth blue move
// is needed. A unique such move can be captured. In that case select
// another red edge to move to the end of the sequence.
bool robust(Bits red, Bits blue) {
  Bits o=options(red,blue);
  if (!o) return false;
  if (population(o)>=2) return true;
  for (Bits m=red; m; m&=m-1) {
    Bits x=lowest(m);
    if (options((red^x)|o,blue,x)) return true;
  }
  return false;
}

// After a fifth red takes the sole robust third blue, we can set a red
// aside to recover a level-four game, or play directly into level five.
bool recover(Bits red, Bits blue) {
  Bits available=all&~(red|blue);
  for (Bits x=red; x; x&=x-1)
    for (Bits u=available; u; u&=u-1)
      if (options(red^lowest(x),blue|lowest(u),lowest(x))) return true;
  for (Bits x=available; x; x&=x-1)
    for (Bits y=x&(x-1); y; y&=y-1)
      for (Bits z=y&(y-1); z; z&=z-1)
        if (checked(position(red,blue|lowest(x)|lowest(y)|lowest(z)),5))
          return true;
  return false;
}

// Four interruptions through i have been seen. The third blue can
// depend on them, and must tolerate the fifth if not already known.
bool safeThird(Bits r, Bits blue, Bits preferred) {
  Bits hits=0;
  for (int phase=0; phase<2; ++phase) {
    Bits candidates=all&~(r|blue)&(phase?~preferred:preferred);
    for (Bits u=candidates; u && population(hits)<2; u&=u-1)
      if (robust(r,blue|lowest(u))) hits|=lowest(u);
  }
  if (!hits) return false;
  return population(hits)>=2 || recover(r|hits,blue);
}

bool safeSecond(Bits red, Bits blue) {
  Bits o=options(red,blue);
  if (!o) return false;
  for (Bits i=all&~(red|blue); i; i&=i-1)
    if (!safeThird(red|lowest(i),blue,o)) return false;
  return true;
}

// The fourth red may arrive even before the second blue is paid.
// If it takes that intended edge, replace the second blue now.
bool replaceSecond(Bits red, Bits p, Bits captured) {
  for (Bits t=all&~(red|p|captured); t; t&=t-1)
    if (safeThird(red|captured,p|lowest(t),all)) return true;
  return false;
}

Bits readEdges(const char *s) {
  Bits r=0;
  for (; *s; s+=2) {
    int i=s[0]-'0',j=s[1]-'0';
    assert(0<=i && i<j && j<10 && !(r&edgeMask[i][j]));
    r|=edgeMask[i][j];
  }
  return r;
}

void endFile() {
  assert(std::fgetc(source)==EOF && !std::ferror(source));
  std::fclose(source);
}

int main(int argc, char **argv) {
  if (argc!=3 || !(source=std::fopen(argv[1],"rb"))) return 2;
  int id=0;
  for (int i=0; i<10; ++i) for (int j=i+1; j<10; ++j) {
    edgeMask[i][j]=edgeMask[j][i]=1ULL<<id;
    edgeList[id++]={i,j};
  }
  assert(id==45);
  visit(position(edgeMask[0][1],0),0);
  endFile();
  std::printf("K401 verified %lld bytes %lld replies %lld targets\n",
              bytesRead,responses,targets);
  done.clear();
  bytesRead=responses=targets=0;
  if (!(source=std::fopen(argv[2],"rb"))) return 2;
  for (const auto &line : extra) {
    Bits r=readEdges(line.red),b=readEdges(line.blue);
    assert(population(r)==1+population(b));
    int k=population(b);
    assert(k==4 || k==5);
    Board z=position(r,b);
    z.verify();
    levels[k].push_back(z);
  }
  endFile();
  std::printf("Additional %lld bytes %lld replies %lld targets\n",
              bytesRead,responses,targets);
  for (int k=1; k<=5; ++k) {
    for (const Board &b: levels[k]) indexAt[k][signatureOf(b)].push_back(b);
    std::printf("Level %d has %zu positions\n",k,levels[k].size());
  }
  const Bits p=edgeMask[8][9];
  for (int code: {2,4,23,24}) {
    Bits f=edgeMask[code/10][code%10];
    Bits q=edgeMask[0][1]|f;
    assert(checked(position(q,p),1));
    struct Permutation { int to[45]; };
    std::vector<Permutation> group;
    int a[10]={0,1,2,3,4,5,6,7,8,9};
    do {
      do {
        if (edgeMask[a[0]][a[1]]!=edgeMask[0][1] ||
            edgeMask[a[code/10]][a[code%10]]!=f ||
            edgeMask[a[8]][a[9]]!=p) continue;
        Permutation map;
        for (int j=0; j<45; ++j)
          map.to[j]=__builtin_ctzll(edgeMask[a[edgeList[j].u]][a[edgeList[j].v]]);
        group.push_back(map);
      } while (std::next_permutation(a+4,a+10));
    } while (std::next_permutation(a,a+4));
    bool covered[45][45]={};
    int count=0,urgentCount=0,reps=0;
    for (int j=0; j<45; ++j) {
      Bits g=1ULL<<j;
      if (g&(p|q)) continue;
      Bits r=q|g;
      Bits o=options(r,p);
      assert(o);
      bool urgent=code<10 && (g==edgeMask[0][8] || g==edgeMask[0][9]);
      if (urgent) assert(o==(edgeMask[0][8]^edgeMask[0][9]^g));
      for (int k=0; k<45; ++k) {
        Bits h=1ULL<<k;
        if (h&(r|p|(urgent?o:0))) continue;
        ++count;
        if (urgent) ++urgentCount;
        if (!urgent && code<10 && (h==edgeMask[0][8] || h==edgeMask[0][9])) continue;
        if (covered[j][k]) continue;
        Bits s=r|h;
        bool ok=false;
        for (int phase=0; phase<(urgent?1:2) && !ok; ++phase)
          for (Bits m=all&~(s|p)&(phase?~o:o); m && !ok; m&=m-1)
            ok=safeSecond(s,p|lowest(m)) && (urgent || replaceSecond(s,p,lowest(m)));
        if (!ok) std::fprintf(stderr,"Failure at %d %d %d\n",code,j,k);
        assert(ok);
        ++reps;
        for (const auto &map: group) covered[map.to[j]][map.to[k]]=true;
        assert(covered[j][k]);
      }
    }
    std::printf("f=%02d %d pairs, %d urgent, %d representatives\n",
                code,count,urgentCount,reps);
    std::fflush(stdout);
  }
}
