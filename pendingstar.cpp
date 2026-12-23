#define main parent_main
#include "replay15.cpp"
#undef main
#include <vector>

// Unroll the first two plies of the existing K401 transcript, retaining the
// positions checked there. The standard reader handles every continuation.
std::vector<Board> levels[3];
void visit(const Board &b, int depth) {
  Key h = b.key(true);
  if (done.count(h)) return;
  levels[depth].push_back(b);
  if (depth == 2) {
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

bool checked(const Board &a, int depth) {
  int p[10];
  for (const auto &b: levels[depth])
    if (same(a,b,0,p,0)) return true;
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
  std::printf("Reached %zu and %zu positions\n",levels[1].size(),levels[2].size());
  for (int f: {2,4,23,24}) {
    Board a=root;
    a.play(f/10,f%10,1);
    a.play(8,9,-1);
    assert(checked(a,1));
    int counts[46]={};
    for (int i=0; i<10; ++i)
      for (int j=i+1; j<10; ++j) if (a.freeMove(i,j)) {
        Board b=a;
        b.play(i,j,1);
        int n=0;
        bool urgent = f<10 && i==0 && j>=8;
        for (int x=0; x<10; ++x)
          for (int y=x+1; y<10; ++y) if (b.freeMove(x,y)) {
            Board z=b;
            z.play(x,y,-1);
            if (!checked(z,2)) continue;
            if (urgent) assert(x==0 && y==17-j);
            ++n;
          }
        assert(urgent ? n==1 : n>=2);
        ++counts[n];
      }
    std::printf("%02d",f);
    for (int i=0; i<46; ++i)
      if (counts[i]) std::printf(" %d:%d",i,counts[i]);
    std::puts("");
  }
}
