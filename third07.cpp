// Alternate third move after 57/01 13/02 04.
#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main

#include <iostream>
#include <map>
#include <string>

long long exits[7],pairs[7],merges[7],nested[7];
const string digits="0123456789abC";
map<string,string> proof;
int label(char c) {
  auto p=digits.find(c);
  assert(p!=string::npos);
  return int(p);
}
struct Game {
  int d[13] = {-1,-1,-1,-1,-1,-1,0,1,1,1,1,1,3};
  bool used[13][13] = {};
  bool live[12];
  string line;
  Game(){
    for(int t=0;t<12;t++) {
      live[t]=true;
      if(t!=6)used[12][t]=used[t][12]=true;
    }
  }
  void play(int i,int j,int sign) {
    assert(i>=0 && j>=0 && i<13 && j<13 && i!=j && !used[i][j]);
    used[i][j]=used[j][i]=true;
    d[i]+=sign; d[j]+=sign;
    assert(d[12]<=4);
    line+=digits[min(i,j)]; line+=digits[max(i,j)];
  }
  bool unmatched(int i,int x,int y) const {return used[x][i]!=used[y][i];}
  void removePair(int x,int y,int goal) {
    assert(x<12 && y<12 && x!=y && live[x] && live[y]);
    live[x]=live[y]=false;
    int single=unmatched(12,x,y);
    for(int i=0;i<12;i++)if(live[i]&&unmatched(i,x,y)) {
      ++single; ++d[i];
    }
    assert(d[x]+d[y]+2*!used[x][y]+single%2<=goal);
  }
  void removeLow(int v) {
    assert(v<12 && live[v]);
    live[v]=false;
    int spokes=!used[v][12];
    for(int i=0;i<12;i++)if(live[i]&&!used[v][i]) {
      ++spokes; ++d[i];
    }
    assert(d[v]+spokes%2<=-4);
  }
  void finish(int depth){
    const auto it=proof.find(line);
    if(it==proof.end())cerr<<line<<endl;
    assert(it!=proof.end());
    string a=it->second;
    proof.erase(it);
    int x=label(a[2]), y=label(a[3]);
    assert(x<12&&y<12&&x!=y);
    bool alone=a.substr(0,2)=="--", merge=a.substr(4,2)=="**";
    int v=-1;
    if(alone) {
      assert(!merge);
      ++pairs[depth];
      play(x,y,-1);
    }else{
      v=label(a[0]);
      assert(v<12&&v!=x&&v!=y);
      play(v,label(a[1]),-1);
    }
    int slack=0;
    if(merge){
      ++merges[depth];
      live[x]=live[y]=false;
      d[v]+=unmatched(v,x,y);
      slack=-d[x]-d[y]-2*!used[x][y]-unmatched(v,x,y);
    }else removePair(x,y,alone?-6:0);
    if(!alone)removeLow(v);
    if(!merge&&a.substr(4,2)!="--"){
      ++nested[depth];
      removePair(label(a[4]),label(a[5]),0);
    }
    int no[12],n=0;
    for(int i=0;i<12;i++)if(live[i])no[n++]=i;
    assert(n+merge<=10);
    Board b(n+merge);
    for(int k=0;k<n;k++) {
      b.s[k]=4-d[no[k]];
      for(int l=0;l<k;l++)if(!used[no[k]][no[l]])b.flip(k,l);
      if(merge&&unmatched(no[k],x,y))b.flip(k,n);
    }
    if(merge){
      b.s[n]=slack;
      assert(b.single(n)==unmatched(12,x,y));
    }
    for(int k=0;k<n;k++)assert(b.single(k)==!used[no[k]][12]);
    assert(b.fixed());
  }
  // Alice to move. Labels 8 through B are interchangeable before first use.
  enum Path {Initial,Second,Ordinary,Special,Build,Fresh,Finish};
  void stage(int fresh,int depth,Path path,int t=-1) const {
    assert(depth>=0&&depth<=6);
    for(int j=1;j<=12;j++)for(int i=0;i<j;i++)if(!used[i][j]) {
      if(j<12&&j>fresh&&!(i==fresh&&j==fresh+1))continue;
      Game g=*this;
      g.play(i,j,1);
      int r=max(fresh,j==12?0:j+1);
      bool two=i==2||j==2;
      if(path==Initial&&i==0){
        g.play(1,2,-1);g.stage(r,1,Second,j);
      }else if(path==Second&&two){
        int y=i+j-2;
        if(min(t,y)==5&&max(t,y)==6){
          g.play(2,3,-1);g.stage(r,2,Special);
        }else{
          int w=t==5||y==5?6:5;
          g.play(0,w,-1);g.stage(r,2,Ordinary,w);
        }
      }else if(path==Ordinary&&i==0){
        g.play(2,t,-1);g.stage(r,3,Finish);
      }else if(path==Special&&two){
        g.play(0,3,-1);g.stage(r,3,Build,i+j-2);
      }else if(path==Build&&depth==3&&i==0){
        if(t==4){
          assert(r<12);
          g.play(0,r,-1);g.stage(r+1,4,Fresh,r);
        }else{
          g.play(2,4,-1);g.stage(r,4,Build,-1);
        }
      }else if(path==Build&&depth==4&&two){
        g.play(1,4,-1);g.stage(r,5,Finish);
      }else if(path==Fresh&&depth==4&&i==0){
        g.play(2,t,-1);g.stage(r,5,Fresh,t);
      }else if(path==Fresh&&depth==5&&two){
        g.play(1,t,-1);g.stage(r,6,Finish);
      }else{
        ++exits[depth];
        g.finish(depth);
      }
      if(depth==0&&i==0){printf("through 0%d %lld %lld\n",j,fixedResponses,fixedMisses);fflush(stdout);}
    }
  }
};
int main(){
  string line,a;
  while(cin>>line){
    assert(cin>>a);
    assert(a.size()==6);
    assert(proof.emplace(line,a).second);
  }
  assert(cin.eof());
  Game g;
  g.play(5,7,1);g.play(0,1,-1);
  g.play(1,3,1);g.play(0,2,-1);
  g.play(0,4,1);g.play(0,7,-1);
  g.line.clear();g.stage(8,0,Game::Initial);
  assert(proof.empty());
  for(int d=0;d<7;d++)printf("%d %lld %lld %lld %lld\n",d,exits[d],pairs[d],merges[d],nested[d]);
  printf("%lld replies %lld misses\n",fixedResponses,fixedMisses);
}
