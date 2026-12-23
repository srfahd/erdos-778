// Final two branches of the mixed interruption at U4.
#define FIXED_SLOTS
#define ELEVEN_BOUND
#define main unused_fixed_main
#include "replay15.cpp"
#undef main

#include <iostream>
#include <map>
#include <string>

constexpr int c = 12;
const string letters = "0123456789abc";
map<string,string> proof;
long long visits[9], records[9], alone[9], nested[9], sums[9];

int label(char x) {
  size_t v = letters.find(x);
  assert(v != string::npos);
  return int(v);
}

struct Game {
  int d[13] = {-1,-1,-1,-1,-1,0,0,0,1,1,1,1,3};
  bool used[13][13] = {};
  bool live[13];
  string path;

  Game() {
    for (int i = 0; i <= c; ++i) {
      live[i] = true;
      if (i < 5 || i > 7) used[c][i] = used[i][c] = true;
    }
  }

  bool free(int i, int j) const { return i != j && !used[i][j]; }

  void play(int i, int j, int sign) {
    assert(i >= 0 && i <= c && j >= 0 && j <= c && free(i,j));
    used[i][j] = used[j][i] = true;
    d[i] += sign; d[j] += sign;
    path += letters[min(i,j)]; path += letters[max(i,j)];
  }

  // Any consistent ordering suffices. All scores and edges are encoded.
  Key key() const {
    int p[12];
    long long w[12], z[12];
    int spokes = 0;
    for (int i = 0; i < c; ++i) {
      int n = 0;
      for (int j = 0; j <= c; ++j) n += used[i][j];
      if (i < 5 || i > 7) --n;
      p[i] = i;
      spokes += free(i,c);
      w[i] = 325 * free(i,c) + 15 * d[i] + n;
    }
    assert(d[c] == 6 - spokes);
    for (int i = 0; i < c; ++i) {
      z[i] = w[i] * 7773141;
      for (int j = 0; j < c; ++j)
        if (!free(i,j)) z[i] += w[j] * w[j];
    }
    sort(p,p+c,[&](int i,int j) {
      return z[i] != z[j] ? z[i] < z[j] : i < j;
    });
    Key k = 1;
    for (int i = 0; i < c; ++i) {
      int a = p[i];
      assert(-8 <= d[a] && d[a] <= 7);
      k = k * 32 + (d[a] + 8 + 16 * free(a,c));
      for (int j = 0; j < i; ++j) k = k * 2 + free(a,p[j]);
    }
    return k;
  }

  void drop(int x, int y, int bound) {
    assert(x != y && live[x] && live[y]);
    live[x] = live[y] = false;
    int h = 0;
    for (int i = 0; i <= c; ++i) if (live[i] && free(i,x) != free(i,y)) {
      ++d[i]; ++h;
    }
    assert(d[x] + d[y] + 2 * free(x,y) + h % 2 <= bound);
  }

  void low(int v) {
    assert(live[v]);
    live[v] = false;
    int h = 0;
    for (int i = 0; i <= c; ++i) if (live[i] && free(i,v)) {
      ++d[i]; ++h;
    }
    assert(d[v] + h % 2 <= -4);
  }

  void finish(int t) {
    ++visits[t];
    auto k = key();
    if (done.count(k)) return;
    ++records[t];
    auto it = proof.find(path);
    if (it == proof.end()) cerr << "missing " << path << endl;
    assert(it != proof.end());
    string s = it->second;
    proof.erase(it);
    int x = label(s[2]), y = label(s[3]);
    bool merged = s.substr(4,2) == "**";
    int slack = 0;
    if (s.substr(0,2) == "--") {
      assert(!merged);
      ++alone[t];
      play(x,y,-1);
      drop(x,y,-6);
    } else {
      int v = label(s[0]);
      play(v,label(s[1]),-1);
      if (merged) {
        assert(x != y && v != x && v != y);
        live[x] = live[y] = false;
        int unmatched = free(v,x) != free(v,y);
        d[v] += unmatched;
        slack = -d[x] - d[y] - 2*free(x,y) - unmatched;
      } else drop(x,y,0);
      low(v);
    }
    if (!merged && s.substr(4,2) != "--") {
      ++nested[t];
      drop(label(s[4]),label(s[5]),0);
    }
    int id[13], n = 0;
    for (int i = 0; i <= c; ++i) if (live[i]) id[n++] = i;
    Board b(n + merged);
    if (merged) { b.s[n] = slack; ++sums[t]; }
    for (int i = 0; i < n; ++i) {
      b.s[i] = 4 - d[id[i]];
      if (merged && free(id[i],x) != free(id[i],y)) b.flip(i,n);
      for (int j = 0; j < i; ++j)
        if (free(id[i],id[j])) b.flip(i,j);
    }
    for (int i = 0; i < b.n; ++i) assert(!b.single(i));
    assert(b.fixed());
    done.insert(k);
  }

  void star(int r) const {
    for (int j = 1; j <= c; ++j) for (int i = 0; i < j; ++i)
      if (free(i,j)) {
        Game g = *this;
        g.play(i,j,1);
        if (i != 8 && j != 8) {
          if (r) g.finish(r + 4);
          continue;
        }
        bool found = false;
        for (int v : {3,2,5,6,7,9,10,11}) if (g.free(8,v)) {
          g.play(8,v,-1);
          found = true;
          g.star(r + 1);
          break;
        }
        assert(found);
      }
  }

  void other(int x, int r = 0, int w = -1, int first = -1) const {
    for (int j = 1; j <= c; ++j) for (int i = 0; i < j; ++i)
      if (free(i,j)) {
        Game g = *this;
        g.play(i,j,1);
        auto hit = [&](int v) { return i == v || j == v; };
        if (r == 0 && !hit(2)) {
          ++visits[0]; // proved on the small board in the text
        } else if (r == 0 && x == 8 && hit(8)) {
          g.play(1,8,-1);
          g.other(x,1);
        } else if (r == 0 || (r == 1 && hit(1))) {
          int y = i+j-(r == 0 ? 2 : 1);
          int u = 5;
          while (u == x || u == y) ++u;
          int f = r == 1 ? 1 : y == 8 ? 2 : 0;
          g.play(f,u,-1);
          g.other(x,2,u,f);
        } else if (r == 2 && hit(first)) {
          g.play(first == 0 ? 2 : 0,w,-1);
          g.other(x,3);
        } else g.finish(r);
      }
  }
};

int main() {
  string path, s;
  while (cin >> path) {
    assert(cin >> s);
    assert(s.size() == 6 && proof.emplace(path,s).second);
  }
  assert(cin.eof());
  for (int x : {3,4,5,8,9,0}) {
    Game g;
    string prefix = x ? string("480113020") + letters[x] + "12" : "480118020803";
    for (int i = 0; i < 12; i += 2)
      g.play(label(prefix[i]),label(prefix[i+1]),i % 4 ? -1 : 1);
    g.path = x ? prefix.substr(8,2) : "e";
    if (x) g.other(x); else g.star(0);
    printf("%d %lld replies %lld misses\n",x,fixedResponses,fixedMisses);
    fflush(stdout);
  }
  assert(proof.empty());
  for (int i = 0; i < 9; ++i)
    printf("%d %lld %lld %lld %lld %lld\n",i,visits[i],records[i],alone[i],sums[i],nested[i]);
}
