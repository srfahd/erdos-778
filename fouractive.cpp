// K4,4 active crossing within two groups of eight.
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstring>

using namespace std;

using Profile = array<int, 3>;
constexpr Profile profiles[] = {{0,2,2}, {1,1,2}};
Profile initial[2];

bool safe(Profile m) {
    sort(m.begin(), m.end());
    for (Profile r: profiles)
        if (m[0] >= r[0] && m[1] >= r[1] && m[2] >= r[2])
            return true;
    return false;
}

bool terminal(int red) {
    int d[2][4] = {};
    for(int i=0;i<16;++i) {
        d[0][i/4] += (red >> i) & 1;
        d[1][i%4] += (red >> i) & 1;
    }
    if (d[0][0] + d[1][0] < 5)
        return false;
    for (int k=0;k<2;k++) {
        if (d[k][0] < 2)
            return false;
        Profile m = initial[k];
        for (int i=0;i<3;i++)
            m[i] += d[k][0] + d[k][i+1] - 4;
        if (!safe(m))
            return false;
    }
    return true;
}
constexpr int size3 = 43046721; // 3^16
unsigned char memo[size3];
int power[16];
long long states;

bool solve(int red, int blue, int key, bool alice) {
  if ((red | blue) == 65535)
    return terminal(red);
  if (memo[key])
    return memo[key] == 2;
  ++states;
  for (int i = 0; i < 16; ++i) {
    int move = 1 << i;
    if ((red | blue) & move)
      continue;
    bool value = alice ? solve(red | move, blue, key + power[i], false)
                       : solve(red, blue | move, key + 2 * power[i], true);
    if (value == alice) {
      memo[key] = 1 + alice;
      return alice;
    }
  }
  memo[key] = 2 - alice;
  return !alice;
}

int main() {
  power[0] = 1;
  for (int i = 1; i < 16; ++i)
    power[i] = 3 * power[i - 1];
  int cases = 0;
  for(int a=0;a<2;a++)
    for(int b=a;b<2;b++) {
      initial[0]=profiles[a];
      initial[1]=profiles[b];
      memset(memo,0,sizeof memo);
      states=0;
      if (!solve(0,0,0,true))
        return 1;
      ++cases;
      printf("%d %d verified %lld\n",a,b,states);
    }
  return cases!=3;
}
