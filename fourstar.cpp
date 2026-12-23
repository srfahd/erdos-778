#define main parent_main
#include "replay15.cpp"
#undef main
#include <vector>

// Unroll the first three full rounds of the existing K401 transcript, retaining the
// positions checked there. The standard reader handles every continuation.
std::vector<Board> levels[4];
void visit(const Board &b, int depth) {
  Key h = b.key(true);
  if (done.count(h)) return;
  levels[depth].push_back(b);
  if (depth == 3) {
    b.verify();
    return;
  }
  assert(readByte() == 254);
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
std::unordered_map<Bits,std::vector<Board>> indexAt[4];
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
    if (checked(b,level)) out|=lowest(m);
  }
  return out;
}

// With only the last two payments pending, a suitable third blue move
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

bool exceptional(Bits red, Bits f) {
  if (f!=edgeMask[0][2] && f!=edgeMask[2][3]) return false;
  for (int a=4; a<=7; ++a) for (int b=4; b<=7; ++b) if (a!=b)
    if (red==(edgeMask[0][1]|f|edgeMask[8][a]|edgeMask[9][b])) return true;
  return false;
}

int main(int argc, char **argv) {
  if (argc!=2 || !(source=std::fopen(argv[1],"rb"))) return 2;
  Board root(10);
  for (int i=0; i<10; ++i) {
    root.s[i] = i<4 ? 1 : -1;
    for (int j=0; j<i; ++j) root.flip(i,j);
  }
  root.play(0,1,1);
  visit(root,0);
  assert(std::fgetc(source)==EOF && !std::ferror(source));
  std::fclose(source);
  std::printf("K401 verified %lld bytes %lld replies %lld targets %zu fixed states\n",
              bytesRead,responses,targets,solved.size());
  std::printf("Reached %zu, %zu and %zu positions\n",levels[1].size(),levels[2].size(), levels[3].size());
  int id=0;
  for (int i=0; i<10; ++i) for (int j=i+1; j<10; ++j) {
    edgeMask[i][j]=edgeMask[j][i]=1ULL<<id;
    edgeList[id++]={i,j};
  }
  assert(id==45);
  for (int k=1; k<=3; ++k)
    for (const Board &b: levels[k]) indexAt[k][signatureOf(b)].push_back(b);

  const Bits p=edgeMask[8][9];
  for (int code: {2,4,23,24}) {
    Bits f=edgeMask[code/10][code%10];
    Bits q=edgeMask[0][1]|f;
    assert(checked(position(q,p),1));
    int count=0,urgentCount=0,special=0;
    for (Bits mg=all&~(p|q); mg; mg&=mg-1) {
      Bits g=lowest(mg),r=q|g;
      Bits o=options(r,p);
      assert(o);
      bool urgent=code<10 && (g==edgeMask[0][8] || g==edgeMask[0][9]);
      if (urgent) assert(o==(edgeMask[0][8]^edgeMask[0][9]^g));
      for (Bits mh=all&~(r|p|(urgent?o:0)); mh; mh&=mh-1) {
        Bits s=r|lowest(mh);
        if (urgent) {
          assert(robust(s,p|o));
          ++urgentCount;
        } else if (exceptional(s,f)) {
          ++special;
        } else {
          int hits=0;
          for (int pass=0; pass<2; ++pass) {
            Bits mask=(pass?~o:o);
            for (Bits m=all&~(s|p)&mask; m && hits<2; m&=m-1)
              if (robust(s,p|lowest(m))) ++hits;
          }
          assert(hits>=2);
          ++count;
        }
      }
    }
    if (code==2 || code==23) {
      Bits s=q|edgeMask[4][8]|edgeMask[5][9];
      assert(checked(position(s,p|edgeMask[6][8]|edgeMask[7][8]),3));
      Board b=position(s|edgeMask[7][8],
                       p|edgeMask[6][8]|edgeMask[6][9]|edgeMask[7][9]);
      b.target(4,6,9,-1);
    }
    std::printf("f=%02d normal %d urgent %d special %d\n",
                code,count,urgentCount,special);
  }
}
