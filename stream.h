static int linkCount;
static W urls[16][1700];
static void citation(W*p){
 if(linkCount>=16||!matches(p,L"type",L"url_citation"))return;
 W*u=read(p,"url",urls[linkCount]);if(!prefix(u,L"https://"))return;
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
