// Final branches of the interruption using one or two fresh leaves at U4.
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
unordered_set<Key,Hash> started;
long long visits[9], records[9], alone[9], nested[9], sums[9];

int label(char x) {
  size_t v = letters.find(x);
  assert(v != string::npos);
  return int(v);
}

struct Game {
  int d[13], initialSpokes;
  bool used[13][13] = {};
  bool live[13];
  string path;

  Game(char mode) {
    // p leaves 5,6,8 fresh. z and m leave 5,8,9 fresh.
    // e sets all spokes aside and bounds 5 through B by one.
    initialSpokes = mode == 'e' ? 0 : (1<<5)|(1<<8)|(1<<(mode=='p'?6:9));
    for (int i = 0; i < c; ++i) {
      live[i] = true;
      bool fresh = (initialSpokes>>i)&1;
      d[i] = i<5 ? -1 : fresh ? 0 : 1;
      used[c][i] = used[i][c] = !fresh;
    }
    live[c] = true;
    d[c] = initialSpokes ? 3 : 4;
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
      if (!(initialSpokes >> i & 1)) --n;
      p[i] = i;
      spokes += free(i,c);
      w[i] = 325 * free(i,c) + 15 * d[i] + n;
    }
    assert(d[c] == (initialSpokes ? 6 - spokes : 4));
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
          if (r) g.finish(0);
          continue;
        }
        bool found = false;
        for (int v : {3,2,4,5,6,7,10,11}) if (g.free(8,v)) {
          g.play(8,v,-1);
          found = true;
          g.star(r + 1);
          break;
        }
        assert(found);
      }
  }

  void contact(int r = 0, int w = -1) const {
    const bool both = path[0] == 'z';
    for (int j = 1; j <= c; ++j) for (int i = 0; i < j; ++i)
      if (free(i,j)) {
        Game g = *this;
        g.play(i,j,1);
        if (r == 0 && both) {
          if (i == 3 && j == 4) continue;  // 34 in barefour.cpp
          if (i == 2 && j == 5) continue;  // m below
          if (i == 2 && j == 9) continue;  // 28 by 8<->9
        }
        if (r == 0 && (i == 2 || j == 2)) {
          int u = i + j - 2;
          int a = u == 9 ? 9 : u == 5 ? 6 : 5;
          g.play(0,a,-1); g.contact(1,a);
        } else if (r == 1 && i == 0 && w == 9) {
          int a = j == 5 ? 6 : 5;
          g.play(0,a,-1); g.contact(2,a);
        } else if ((r == 1 || r == 2) && i == 0) {
          g.play(2,w,-1); g.contact(3);
        } else g.finish(both ? 2 : 1);
      }
  }

  // The continuation after red 25 with two fresh endpoints of 89.
  void next(int r = 0, int w = 3, bool reverse = false) const {
    Key k = key();
    if (started.count(k)) return;
    if (r == 2) {
      if (free(2,4)) {
        w = 4;
        for (int v = 6; v <= 11; ++v)
          if (!free(0,v) && !free(2,v)) reverse = true;
      } else {
        for (int v : {6,7,10,11}) if (free(0,v) && free(2,v)) {
          w = v; break;
        }
        assert(w > 4);
      }
    }
    int t = r == 0 ? 0 : r == 1 ? 2 :
            w == 4 ? (reverse ? 4-r : r-1) : r == 2 ? 1 : r == 3 ? 0 : 2;
    Game a = *this;
    a.play(t,w,-1);
    for (int j = 1; j <= c; ++j) for (int i = 0; i < j; ++i)
      if (a.free(i,j)) {
        Game g = a;
        g.play(i,j,1);
        if (r < (w == 4 ? 3 : 4) && (i == t || j == t))
          g.next(r+1,w,reverse);
        else g.finish(3);
      }
    started.insert(k);
  }
};

int main() {
  string path, s;
  while (cin >> path) {
    assert(cin >> s);
    assert(s.size() == 6 && proof.emplace(path,s).second);
  }
  assert(cin.eof());
  for (char mode : string("epzm")) {
    done.clear();
    Game g(mode);
    string prefix = mode == 'e' ? "890118020803" : "890113020412";
    if (mode == 'm') prefix += "25";
    for (int i = 0; i < int(prefix.size()); i += 2)
      g.play(label(prefix[i]),label(prefix[i+1]),i % 4 ? -1 : 1);
    g.path = mode;
    if (mode == 'e') g.star(0);
    else if (mode == 'm') g.next();
    else g.contact();
    printf("%c %lld replies %lld misses\n",mode,fixedResponses,fixedMisses);
    fflush(stdout);
  }
  assert(proof.empty());
  for (int i = 0; i < 4; ++i)
    printf("%d %lld %lld %lld %lld %lld\n",i,visits[i],records[i],alone[i],sums[i],nested[i]);
  printf("%zu openings\n",started.size());
}
