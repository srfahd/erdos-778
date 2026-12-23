#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main
int main(){
 // The two-contact tests. Order 1,4,5,6,7,8,9,A,B,c.
 int n=0;
 for(int x:{4,5,8,10})for(int kind=0;kind<=2;kind++) for(int w:{8,9}){
   if(w==9&&!(x==8&&kind==1))continue;
   if(x==8&&kind==2)continue;
   int p[13]={},r=0;
   Board b(10);
   for(int i:{1,4,5,6,7,8,9,10,11,12}){
     p[i]=r++;
     for(int j:{1,4,5,6,7,8,9,10,11})
       if(j<i&&(i!=12||(5<=j&&j<=7))) b.flip(p[i],p[j]);
   }
   for(int i:{1,4,5,6,7,8,9,10,11,12}){
     int u=i==1||i==12?1:i==4?2:3;
     if(kind==1)u+=(i==1)-(i==w);
     if(kind==2)u+=(i==x)-(i==w);
     b.s[p[i]]=countBits(b.a[p[i]])-2*u;
   }
   b.play(p[8],p[9],-1);
   if(kind!=2)b.play(p[1],p[x],-1);
   assert(b.fixed());n++;
 }
 printf("%d %lld %lld\n",n,fixedResponses,fixedMisses);fflush(stdout);

 int edges[]={0x14,0x24,0x34,0x45,0x48,0x4a,0x12,0x15,0x18,0x1a};
 for(int h:edges){
   int p[13],n=0;
   int t=h==0x24?4:h==0x12?1:11;
   for(int i=1;i<=12;i++)if(i!=2&&i!=t)p[i]=n++;
   assert(n==10);
   Board b(10);
   for(int i=1;i<12;i++)if(i!=2&&i!=t){
     b.s[p[i]]=3+ (i<=4?1:i<8?0:-1)+2*(i==1||(i==11&&h==0x12));
     for(int j=i+1;j<=12;j++)if(j!=2&&j!=t&&(j<12||(i>=5&&i<=7))) b.flip(p[i],p[j]);
   }
   b.s[p[12]]=1;
   int g=h==0x12||h==0x15||h==0x18||h==0x1a?0x34:0x13;
   for(int e:{0x89,g,h})if(e!=0x24&&e!=0x12)b.play(p[e>>4],p[e&15],-1);
   bool res=b.fixed(); assert(res);
   printf("%02x %d %lld %lld\n",h,res,fixedResponses,fixedMisses);fflush(stdout);
 }
}
