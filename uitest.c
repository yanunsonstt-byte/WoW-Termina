#include "main.c"
#include <assert.h>
static Rect screen,rects[90];
static W labels[90][256],saved[12];
static int pick,visible[90],calls;
int ShowWindow(H x,int n){visible[(N)x]=n;return 1;}
int MultiByteToWideChar(U cp,U flags,char *s,int n,W *d,int size){
 assert(n<=size);for(int i=0;i<n;i++)d[i]=s[i];return n;
}
int GetClientRect(H x,Rect*r){*r=screen;return 1;}
int GetWindowRect(H x,Rect*r){*r=rects[(N)x];return 1;}
int MoveWindow(H x,int l,int t,int w,int h,int repaint){
 assert(l>=0&&t>=0&&w>0&&h>0&&l+w<=screen.r&&t+h<=screen.b);
 rects[(N)x]=(Rect){l,t,l+w,t+h};return 1;
}
int InvalidateRect(H x,H y,int z){return 1;}
H CreatePopupMenu(){return (H)1;}
int DestroyMenu(H x){return 1;}
int AppendMenuW(H x,U y,N n,W*s){return 1;}
int TrackPopupMenu(H x,U flags,int l,int t,int a,H b,H c){assert(l==screen.r-18&&t==52);return pick;}
int RegSetKeyValueW(H x,W*a,W*k,U t,H val,U n){assert(eq(k,L"Language"));saved[0]=0;add(saved,val);return 0;}
int SetWindowTextW(H x,const W*v){labels[(N)x][0]=0;append(labels[(N)x],256,v);return 1;}
int GetWindowTextW(H x,W*v,int n){v[0]=0;append(v,n,labels[(N)x]);return len(v);}
N SendMessageW(H x,U m,N a,N b){if(m==0x8010){calls++;add(answer,(W*)b);}if(m==194)append(labels[(N)x],256,(W*)b);return 0;}
H SetFocus(H x){return x;}
int main(){
 for(N i=1;i<90;i++)ui[i]=(H)i;
 for(int i=0;i<4;i++)fields[i]=ui[i+30];
 ready=1;pass=ui[4];chat=ui[22];ask=ui[23];status=ui[24];result=ui[34];submitButton=ui[1];
 int dims[][2]={{934,611},{1024,680},{1280,720},{1366,768},{1920,1080},{2560,1440}};
 for(int i=0;i<6;i++){
  screen=(Rect){0,0,dims[i][0],dims[i][1]};layout();
  assert(rects[68].b<rects[23].t&&rects[61].r<=rects[1].r&&rects[38].r<rects[1].l);
  assert(rects[78].r<rects[69].l&&rects[88].b<rects[87].t&&rects[87].r<rects[54].l&&rects[86].b<rects[88].t);
  assert(rects[69].r<rects[15].l&&rects[70].t>=rects[22].b&&rects[70].b<=rects[23].t);
  assert(rects[15].t==14&&rects[15].b<topY&&rects[15].r==screen.r-18);
  assert(rects[11].r<rects[1].l&&rects[22].b<rects[23].t&&rects[23].b<rects[10].t);
 }
 SetWindowTextW(ask,L"draft");SetWindowTextW(fields[0],L"100");SetWindowTextW(fields[1],L"10");SetWindowTextW(fields[2],L"5");SetWindowTextW(fields[3],L"60");
 calc();intro();pick=2;chooseLanguage();
 assert(eq(saved,L"en")&&eq(labels[1],L"Send")&&eq(labels[15],L"English")&&prefix(labels[34],L"85.00 g net"));
 assert(prefix(labels[22],L"WOW FOREVER\r\nHow"));
 welcome=0;SetWindowTextW(chat,L"history");withImage=1;pick=3;chooseLanguage();
 assert(eq(saved,L"es")&&eq(labels[12],L"Misiones")&&eq(labels[10],L"×  Quitar")&&prefix(labels[34],L"85,00 g netos"));
 pick=1;chooseLanguage();
 assert(eq(saved,L"pt")&&eq(labels[4],L"Entrar com ChatGPT")&&eq(labels[12],L"Missões")&&eq(labels[23],L"draft")&&eq(labels[22],L"history"));
 W imported[120];identity(L"Nome=Teste | Nível=32 | Reino=Lua | Saldo=0",imported);assert(eq(imported,L"Teste - Lua"));
 U ms[]={471,5000,320};assert(median(ms)==471);
 pick=0;chooseLanguage();assert(lang==0);
 search=ui[20];modelHint();assert(visible[77]&&!visible[20]);
 connected=models=1;modelHint();assert(!visible[77]&&visible[20]);connected=models=0;
 for(lang=0;lang<3;lang++){
 for(int i=1;i<=69;i++){
 if(i==9||(i>=16&&i<=18)||i==22||(i>=24&&i<=29)||i==34||i==40||i==44||i==47||i==57||i==67)continue;
 assert(*hint(i)&&!eq(hint(i),hint(0)));
 }
 for(int p=3;p>=0;p--){
 openPage(p);assert(!!visible[23]==!p&&!!visible[1]==!p&&!!visible[38]==!p);
 assert(!!visible[71]==!!p&&!!visible[73]==(p==2)&&!!visible[41]==(p==1));
 assert(!!visible[87]==(p==3)&&!!visible[54]==(p!=0));
 if(p==3){for(lesson=0;lesson<8;lesson++){guideText();assert(*labels[79+lesson]&&*labels[88]&&*exercise(lesson));}lesson=0;}
 assert(*labels[70]&&*labels[69]);
 }}
 const char *stream="data: {\"type\":\"response.output_text.delta\",\"delta\":\"A\"}\n";
 U n=0;while(stream[n]){raw[n]=stream[n];n++;}
 for(U i=0;i<n;i++){raw[n+i]=raw[i];partial(i);}
 assert(!calls);partial(2*n);assert(calls==1&&eq(answer,L"AA")&&scan==2*n);
 bodyEnd=4;requestEnd=7;rawEnd=2*n;jsonEnd=10;
 body[3]=json[9]=request[6]=1;body[4]=json[10]=request[7]=raw[2*n]=2;
 eraseTransfers();assert(!body[3]&&!json[9]&&!request[6]&&!raw[2*n-1]);
 assert(body[4]==2&&json[10]==2&&request[7]==2&&raw[2*n]==2);
 assert(!bodyEnd&&!requestEnd&&!rawEnd&&!jsonEnd);
}
