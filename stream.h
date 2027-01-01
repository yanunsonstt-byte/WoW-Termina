static int linkCount;
static W urls[16][1700];
// An annotation proves the link was supplied, not that its claims are true.
static int sourceKind(W*u){
 if(!prefix(u,L"https://"))return 0;
 W*h=u+8,*end=h;
 while(*end&&*end!='/'&&*end!='?'&&*end!='#'){
 W c=fold(*end++);if(!(c>='a'&&c<='z')&&!(c>='0'&&c<='9')&&c!='.'&&c!='-')return 0;}
 if(h==end||end-h>=96)return 0;
 for(W*q=end;*q;q++)if(*q<=32||*q=='\\'||*q=='"'||(*q>=0x202a&&*q<=0x202e))return 0;
 W host[96];int k=0;for(;h<end;h++)host[k++]=fold(*h);host[k]=0;
 if(eq(host,L"worldofwarcraft.blizzard.com")||eq(host,L"news.blizzard.com"))return 1;
 if(eq(host,L"foreverdb.net")||eq(host,L"www.foreverdb.net"))return 2;
 if(eq(host,L"forevermeta.gg")||eq(host,L"www.forevermeta.gg"))return 3;
 if((eq(host,L"wowhead.com")||eq(host,L"www.wowhead.com"))&&(prefix(end,L"/forever/")||prefix(end,L"/pt/forever/")||prefix(end,L"/es/forever/")))return 4;
 return 5;
}
static W*sourceName(int kind){
 if(kind==1)return L"Blizzard";
 if(kind==2)return L"ForeverDB";
 if(kind==3)return L"ForeverMeta";
 if(kind==4)return L"Wowhead · Forever";
 return TR(L"Confira a edição",L"Check edition",L"Comprueba la edición");
}
static W*noSource(){
 return TR(L"Sem fonte citada. Confira os requisitos no jogo antes de gastar ouro ou pontos.",L"No source cited. Check requirements in game before spending gold or points.",L"Sin fuente citada. Comprueba los requisitos antes de gastar oro o puntos.");
}
static void sourceList(W*dst,int size){
 dst[0]=0;
 if(!linkCount){append(dst,size,noSource());append(dst,size,L"\r\n");return;}
 for(int i=0;i<linkCount;i++){
 W*label=sourceName(sourceKind(urls[i]));
 if(len(dst)+len(label)+len(urls[i])+8>=size)break;
 append(dst,size,label);append(dst,size,L"  ·  ");append(dst,size,urls[i]);append(dst,size,L"\r\n");}
}
static void citation(W*p){
 if(linkCount>=16||!matches(p,L"type",L"url_citation"))return;
 W*u=read(p,"url",urls[linkCount]);if(!sourceKind(u))return;
 for(int i=0;i<linkCount;i++)if(eq(urls[i],u))return;
 for(int i=0;u[i];i++)if(u[i]<=32||u[i]=='"'||u[i]=='\\')return;
 linkCount++;
}
static int events(){
 static W delta[8200];answer[0]=0;linkCount=0;
 for(W*p=json;*p;){
 W*end=p;while(*end&&*end!=10)end++;int more=*end;if(more)*end=0;
 if(prefix(p,L"data:")){
 W*v=ws(p+5);
 if(matches(v,L"type",L"response.output_text.delta"))add(answer,read(v,"delta",delta));
 if(matches(v,L"type",L"response.output_text.annotation.added"))citation(get(v,L"annotation"));
 if(matches(v,L"type",L"response.completed")){
 int fallback=!*answer;
 for(W*q=first(get(get(v,L"response"),L"output"));*q=='{';q=next(q))
 for(W*c=first(get(q,L"content"));*c=='{';c=next(c))if(matches(c,L"type",L"output_text")){
 if(fallback)add(answer,read(c,"text",delta));
 for(W*a=first(get(c,L"annotations"));*a=='{';a=next(a))citation(a);}
 return !!*answer;}
 if(matches(v,L"type",L"error")||matches(v,L"type",L"response.failed"))return 0;}
 if(!more)break;p=end+1;}
 return 0;
}
#ifndef SIM
static U cursor,scan;static int streamed;
static void partial(U end){
 static W line[32768],piece[8200],batch[8200];U used=0;
 // Consume each byte once even when one event spans many reads.
 for(U i=scan;i<end;i++)if(raw[i]=='\n'){
 U start=cursor;cursor=i+1;
 if(i-start<6||i-start>=cap(line)||raw[start]!='d')continue;
 int n=MultiByteToWideChar(65001,8,raw+start,i-start,line,cap(line)-1);if(n<6)continue;line[n]=0;
 W*v=ws(line+5);
 if(prefix(line,L"data:")&&matches(v,L"type",L"response.output_text.delta")&&*read(v,"delta",piece)){
 U k=len(piece);
 if(used+k>=cap(batch)){batch[used]=0;SendMessageW(window,0x8010,0,(N)batch);used=0;}
 for(U j=0;j<k;j++)batch[used++]=piece[j];
 }}
 scan=end;
 if(used){batch[used]=0;SendMessageW(window,0x8010,0,(N)batch);streamed=1;}
}
#endif
