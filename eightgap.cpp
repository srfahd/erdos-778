// Internal game of eightgap.md. Entries 0..3 are low, 4..7 are high.
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdio>

using namespace std;
using Mask = uint32_t;
using Wide = uint64_t;

struct Edge { int u, v; };
Edge edges[28];
Mask star[8], incident[256];
int edgeNumber[8][8], freeDegree[8];
int need[8]={4,3,3,3,4,5,5,5};
constexpr int bits=23;
Wide table[1<<bits];
long long calls, misses;

// Any permutation within each class is safe. Keep all signed requirements.
Wide encode(Mask free) {
    unsigned local[8], score[8], p[8];
    for (int i=0; i<8; ++i) {
        local[i]=(1u<<(max(0,need[i])+4))+freeDegree[i];
        score[i]=local[i]<<7;
    }
    for (Mask f=free; f; f&=f-1) {
        auto [u,v]=edges[__builtin_ctz(f)];
        score[u]+=local[v];
        score[v]+=local[u];
    }
    Wide key=0;
    for (int i=0; i<8; ++i) {
        int j=i;
        while (j>0 && i/4==(j-1)/4 && score[p[j-1]]>score[i]) {
            p[j]=p[j-1];
            --j;
        }
        p[j]=i;
    }
    for (int i=0; i<8; ++i) {
        int u=p[i];
        assert(0<=need[u]+4 && need[u]+4<16);
        key=(key<<4)|(need[u]+4);
        for (int j=0; j<i; ++j)
            key=(key<<1)|((free>>edgeNumber[u][p[j]])&1);
    }
    assert(key!=0);
    return key;
}

// Try a simultaneous pairing on four vertices and one of the opposite class.
bool pairing(Mask free, bool red, int t) {
    int cost[16]={};
    int base=red ? 0 : 4;
    for (int s=1; s<16; ++s) {
        int i=base+__builtin_ctz(s);
        int target=red ? need[i]-t : freeDegree[i]-need[i]-t+1;
        cost[s]=cost[s&(s-1)]+2*max(0,target);
        if (cost[s]>__builtin_popcount(incident[s<<base]&free))
            return false;
    }
    for (int j=0; j<4; ++j) {
        int i=4-base+j;
        int target=red ? need[i]+t : freeDegree[i]-need[i]+t;
        int more=2*max(0,target);
        if (more>freeDegree[i]) continue;
        bool fits=true;
        for (int s=1; s<16; ++s) {
            Mask available=(incident[s<<base]|star[i])&free;
            if (cost[s]+more>__builtin_popcount(available)) {
                fits=false;
                break;
            }
        }
        if (fits) return true;
    }
    return false;
}

bool alice(Mask free, bool red) {
    ++calls;
    int lower=-100, upper=-100, attack=-100;
    for (int i=0; i<4; ++i) {
        lower=max(lower,need[i]-freeDegree[i]);
        upper=max(upper,freeDegree[i+4]-need[i+4]);
        attack=max(attack,need[i]-(freeDegree[i]+red)/2);
    }
    if (!free) return upper>=lower;
    if (upper<attack) return false;
    for (int t=lower; t<=attack; ++t)
        if (pairing(free,false,t)) return false;
    for (int t=upper; t>=attack; --t)
        if (pairing(free,true,t)) return true;

    Wide key=encode(free);
    unsigned slot=((key^(key>>27))*0x9E3779B185EBCA87ULL)>>(64-bits);
    Wide &entry=table[slot];
    if ((entry>>1)==key) return entry&1;
    ++misses;

    // Ordering only. Every free move is included exactly once.
    struct Move { int index, score; };
    Move moves[28];
    int n=0, pref[8];
    for (int i=0; i<4; ++i) {
        pref[i]=need[i]<=0 ? -10 : 14+3*(need[i]*2-freeDegree[i]);
        int j=i+4;
        pref[j]=need[j]>freeDegree[j] ? -10 : 8+3*(freeDegree[j]-2*need[j]);
    }
    for (Mask f=free; f; f&=f-1) {
        int i=__builtin_ctz(f);
        auto [u,v]=edges[i];
        int score=pref[u]+pref[v], j=n++;
        while (j && moves[j-1].score<score) {
            moves[j]=moves[j-1];
            --j;
        }
        moves[j]={i,score};
    }
    bool value=!red;
    for (int j=0; j<n; ++j) {
        int i=moves[j].index;
        auto [u,v]=edges[i];
        need[u]-=red;
        need[v]-=red;
        --freeDegree[u];
        --freeDegree[v];
        bool out=alice(free^(1u<<i),!red);
        need[u]+=red;
        need[v]+=red;
        ++freeDegree[u];
        ++freeDegree[v];
        if (out==red) {
            value=red;
            break;
        }
    }
    entry=2*key+value;
    return value;
}

int main() {
    int i=0;
    for (int u=0; u<8; ++u) {
        freeDegree[u]=7;
        for (int v=u+1; v<8; ++v) {
            edges[i]={u,v};
            star[u]|=1u<<i;
            star[v]|=1u<<i;
            edgeNumber[u][v]=edgeNumber[v][u]=i++;
        }
    }
    for (int j=1; j<256; ++j)
        incident[j]=incident[j&(j-1)]|star[__builtin_ctz(j)];
    bool result=alice((1u<<28)-1,true);
    printf("%s %lld %lld\n",result ? "Alice" : "Bob",calls,misses);
    return result ? 1 : 0;
}
