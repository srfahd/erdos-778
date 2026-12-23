#define ELEVEN_BOUND
#define FRESH_REDUCTION
#include "freshrow.cpp"
#include <sstream>
#include <string>

int label(char c) {
  assert(('0' <= c && c <= '9') || c == 'A');
  return c == 'A' ? 10 : c - '0';
}
bool close256(const Board &x) {
  Option replies[Board::maxMoves];
  int m = choices(x, replies, true);
  for (int j = 0; j < m; ++j) {
    Board y = x;
    y.play(replies[j].i, replies[j].j, -1);
    if (goal(y, 4))
      return true;
  }
  return false;
}
Board after256(string history) {
  Board b(11);
  for (int i = 0; i < 11; ++i)
    b.a[i] = 2047 ^ (1 << i);
  for (int i = 1; i <= 6; ++i)
    b.play(0, i, i <= 2 ? 1 : -1);
  b.s[0] = 2;
  b.play(1, 2, 1);
  b.play(9, 10, 1);
  b.play(5, 6, -1);
  assert(history.size() % 4 == 0);
  for (int i = 0; i < history.size(); i += 2)
    b.play(label(history[i]), label(history[i + 1]), i % 4 == 0 ? 1 : -1);
  return b;
}
#include <set>
using namespace std;

using Edges = set<string>;
string edge(int i, int j) {
  const string digits = "0123456789A";
  assert(i < j);
  return string(1, digits[i]) + digits[j];
}
Edges moves(const Board &b) {
  Edges out;
  for (int i = 0; i < 11; ++i)
    for (int j = i + 1; j < 11; ++j)
      if (b.freeMove(i, j))
        out.insert(edge(i, j));
  return out;
}
string image(string s, const string &p) {
  for (char &c : s)
    c = p[label(c)];
  sort(s.begin(), s.end());
  return s;
}
int commits = 0, stages = 0;

void stage(string line, Edges rest = {}) {
  Board b = after256("573646353849" + line);
  for (string e : moves(b)) {
    if (rest.erase(e))
      continue;
    Board x = b;
    x.play(label(e[0]), label(e[1]), 1);
    assert(close256(x));
    ++commits;
  }
  assert(rest.empty());
  ++stages;
}

int main() {
  Board b = after256("573646353849");
  Edges all = moves(b);
  assert(all.size() == 40);
  int first = 0;
  Edges images;
  for (string p :
       {"0123456789A", "0213456789A", "0125436879A", "0215436879A"}) {
    Edges mapped;
    for (string e : all)
      mapped.insert(image(e, p));
    assert(mapped == all);
    for (int i = 0; i < 11; ++i)
      assert(b.s[i] == b.s[label(p[i])]);
    for (string e : {"13", "14", "34", "37", "39", "3A", "47", "4A"})
      images.insert(image(e, p));
  }
  for (string e : all)
    if (e.find_first_of("345") == string::npos) {
      stage(e + "34");
      ++first;
    } else
      assert(images.erase(e) == 1);
  assert(first == 23 && images.empty());

  Edges at6{"16", "26", "67", "68", "6A"};
  stage("4769", at6);
  for (string e : at6)
    stage("4769" + e + (e == "67" ? "59" : "39"));
  Edges at3{"13", "23", "34", "37", "3A"};
  for (string f : {"14", "4A"}) {
    stage(f + "39", at3);
    for (string e : at3) {
      Edges rest;
      if (f == "14" && e == "13")
        rest.insert("15");
      if (f == "4A" && e == "3A")
        rest.insert("5A");
      stage(f + "39" + e + "59", rest);
    }
  }
  printf("first %d stages %d commitments %d fixed %lld\n", first, stages,
         commits, fixedResponses);

  for (string e : {"13", "34", "37", "39", "3A"}) {
    if (e == "39")
      stage("3945", {"15", "25", "58", "59", "5A"});
    else
      stage(e + "59", {"15", "25", "45", "58", "5A"});
  }
  for (string f : {"15", "25", "58", "5A"}) {
    string s = "3759" + f + "45";
    Edges rest{"15", "25", "58", "5A"};
    assert(rest.erase(f) == 1);
    stage(s, rest);
    for (string e : rest)
      stage(s + e + "39");
  }
  for (string f : {"13", "3A"}) {
    string a = f == "13" ? "34" : "39";
    string c = f == "13" ? "39" : "34";
    string s = f + "5958" + a;
    Edges rest =
        f == "13" ? Edges{"14", "15", "24", "25", "45", "47", "48", "4A", "5A"}
                  : Edges{"09", "16", "19", "26", "29", "67",
                          "68", "69", "6A", "79", "89"};
    stage(s, rest);
    for (string e : rest)
      stage(s + e + c);
  }
  printf("stages %d commitments %d fixed %lld\n", stages, commits,
         fixedResponses);
}
