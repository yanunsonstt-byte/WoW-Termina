// WoW Termina 1.1.3 - portable Windows x64
#include <stddef.h>
typedef wchar_t W;
typedef unsigned int U;
typedef long long N;
typedef void *H;
#define cap(x) (sizeof(x)/sizeof(*x))
#define MAX 4194304
static W profile[3002],question[5002],history[8][8200],answer[8200],body[7600000],json[MAX],key[32768],headers[33000];
static char raw[MAX],request[8100000];
static int lang;
#define TR(pt,en,es) (lang==1?(en):lang==2?(es):(pt))
static int count,busy,choice,models; static W slugs[50][180],names[50][180];
static int len(const W*s){int i=0;while(s[i])i++;return i;}
static void append(W*d,int max,const W*s){int i=len(d);while(*s && i<max-1)d[i++]=*s++;d[i]=0;}
#define add(d,s) append(d,cap(d),s)
static void clear(W*p,int n){volatile W*v=p;while(n--)*v++=0;}
static int prefix(const W*s,const W*t){while(*t)if(*s++!=*t++)return 0;return 1;}
static void escape(const W*s){
 int i=len(body);
 while(*s&&i+3<cap(body)){
 W c=*s++;
 if(c=='"'||c=='\\')body[i++]='\\';
 if(c=='\n'){body[i++]='\\';c='n';}
 body[i++]=c<32?' ':c;
 } body[i]=0;
}
static W* ws(W*);
#include "mentor.h"
#include "payload.h"
static void remember(){
 if(count==8){for(int i=0;i<6;i++){history[i][0]=0;add(history[i],history[i+2]);}count=6;}
 history[count][0]=0;add(history[count],question);count++;
 history[count][0]=0;add(history[count],answer);count++;
}
static W* ws(W*p){while(*p&&*p<=32)p++;return p;}
static W* string(W*p,W*out,int size){
 int i=0;if(*p!='"')return p;
 p++;
 while(*p&&*p!='"'){
 W c=*p++;
 if(c=='\\'&&*p){
 c=*p++;
 if(c=='n')c=10;else if(c=='r')c=13;else if(c=='t')c=9;
 else if(c=='u'){
 c=0;for(int j=0;j<4&&*p;j++){W a=*p++;c=c*16+(a>='0'&&a<='9'?a-'0':(a|32)-87);}
 }}
 if(i+1<size)out[i++]=c;
 }
 if(size)out[i]=0;
 return *p?p+1:p;
}
static int number(W*s){
 int n=0,d=-1;if(!*s)return -1;
 for(;*s;s++){
 if((*s==','||*s=='.')&&d<0){d=0;continue;}
 if(*s<'0'||*s>'9'||d==2||n>999999)return -1;
 n=n*10+*s-'0';if(d>=0)d++;
 }
 return d<0?n*100:d==1?n*10:n;
}
static void money(W*b,N n){
 W tmp[40];int i=39;tmp[i]=0;
 int neg=n<0;if(neg)n=-n;
 do{tmp[--i]='0'+n%10;n/=10;if(i==37)tmp[--i]=lang==1?'.':',';}while(n||i>=36);
 if(neg)tmp[--i]='-';
 append(b,160,tmp+i);
}
extern H GetModuleHandleW(W*),LoadCursorW(H,W*),LoadIconW(H,W*),CreateThread(H,N,U(*)(H),H,U,U*),CreateFontW(int,int,int,int,int,U,U,U,U,U,U,U,U,W*);
extern int CloseHandle(H),SetProcessDPIAware(void),ShowWindow(H,int),GetMessageW(H,H,U,U),TranslateMessage(H),SetWindowTextW(H,const W*),GetWindowTextW(H,W*,int),EnableWindow(H,int),SetWindowPos(H,H,int,int,int,int,U),PostMessageW(H,U,N,N);
extern H SetFocus(H),CreateWindowExW(U,W*,const W*,U,int,int,int,int,H,H,H,H);
extern N DispatchMessageW(H),DefWindowProcW(H,U,N,N),SendMessageW(H,U,N,N);
extern unsigned short RegisterClassW(H);
extern void ExitProcess(U),PostQuitMessage(int);
extern int MultiByteToWideChar(U,U,char*,int,W*,int),WideCharToMultiByte(U,U,W*,int,char*,int,H,H);
extern H WinHttpOpen(W*,U,H,H,U),WinHttpConnect(H,W*,unsigned short,U),WinHttpOpenRequest(H,W*,W*,H,H,H,U);
extern int WinHttpSetTimeouts(H,int,int,int,int),WinHttpSetOption(H,U,H,U),WinHttpSendRequest(H,W*,U,H,U,U,N),WinHttpReceiveResponse(H,H),WinHttpQueryHeaders(H,U,H,H,U*,H),WinHttpReadData(H,H,U,U*),WinHttpCloseHandle(H);
static H window,inst,font,pass,prof,chat,ask,status,submitButton,reset,search,pin,fields[4],result;
static const W* error;
static U httpCode,netCode;
static int stage;
static int keepSession(int verified,U httpStatus){return verified && httpStatus!=401;}

extern H ShellExecuteW(H,W*,W*,H,H,int);
extern int MessageBoxW(H,W*,W*,U);
static int eq(const W*a,const W*b){return len(a)==len(b)&&prefix(a,b);}
static W* skip(W*p){
 int level=0;p=ws(p);
 do{if(*p=='"'){p=string(p,0,0);if(!level)return ws(p);continue;}
 if(*p=='{'||*p=='[')level++;
 else if(*p==']'||*p=='}'){if(!level)return p;level--;if(!level)return ws(p+1);}
 else if(!level&&(*p==','||*p<=32))break;
 p++;}while(*p);return ws(p);
}
static W* get(W*p,W*k){
 W name[80];p=ws(p);if(*p!='{')return L"";
 p=ws(p+1);
 while(*p=='"'){p=ws(string(p,name,80));if(*p!=':')break;p=ws(p+1);
 if(eq(k,name))return p;
 p=skip(p);if(*p!=',')break;p=ws(p+1);}
 return L"";
}
static W* readstr(W*p,W*k,W*dst,int max){
 W*v=get(p,k);dst[0]=0;
 if(*v=='"'){W*end=string(v,dst,max);if(end-v>max&&len(dst)==max-1)dst[0]=0;}return dst;
}
#define read(p,k,b) readstr(p,L##k,b,cap(b))
static int matches(W*p,W*k,W*v){W s[512];return eq(readstr(p,k,s,512),v);}
static W* first(W*p){return *p=='['?ws(p+1):L"";}
static W* next(W*p){p=skip(p);return *p==','?ws(p+1):L"";}
static int hasScope(W*s,W*item){int n=len(item);while(*s){s=ws(s);if(prefix(s,item)&&(s[n]==0||s[n]==' '))return 1;while(*s&&*s!=' ')s++;}return 0;}
static int catalog(){
 models=0;
 for(W*p=first(get(json,L"models"));*p=='{'&&models<50;p=next(p)){
 if(!matches(p,L"visibility",L"list"))continue;
 if(!*read(p,"slug",slugs[models]))continue;
 if(!*read(p,"display_name",names[models]))add(names[models],slugs[models]);models++;}
 return models;
}
#include "stream.h"
static int hx(char c){return c>='0'&&c<='9'?c-'0':(c|32)>='a'&&(c|32)<='f'?(c|32)-87:-1;}
static int param(char*q,char*name,W*d,int max){
 d[0]=0;while(*q&&*q!=' '){
 int i=0;while(name[i]&&q[i]==name[i])i++;
 if(!name[i]&&q[i]=='='){
 q+=i+1;i=0;while(*q&&*q!='&'&&*q!=' '){
 int c=*q++;if(c=='%'){if(hx(q[0])<0||hx(q[1])<0)return 0;c=hx(q[0])*16+hx(q[1]);q+=2;}
 if(c<33||c>126||i>=max-1)return 0;d[i++]=c;}d[i]=0;return i>0;}
 while(*q&&*q!='&'&&*q!=' ')q++;if(*q=='&')q++;}
 return 0;
}
#ifndef SIM
typedef unsigned char B;
extern int BCryptGenRandom(H,B*,U,U),BCryptOpenAlgorithmProvider(H*,W*,H,U),BCryptCloseAlgorithmProvider(H,U),BCryptHash(H,H,U,B*,U,B*,U),BCryptImportKeyPair(H,H,W*,H*,B*,U,U),BCryptVerifySignature(H,H,B*,U,B*,U,U),BCryptDestroyKey(H);
extern int CryptStringToBinaryW(W*,U,U,B*,U*,H,H),CryptBinaryToStringW(B*,U,U,W*,U*);
extern void GetSystemTimeAsFileTime(N*);
extern N GetTickCount64(void);
extern int RegGetValueW(H,W*,W*,U,H,H,U*),RegSetKeyValueW(H,W*,W*,U,H,U);
extern int WSAStartup(int,H),WSACleanup(void),bind(N,H,int),listen(N,int),getsockname(N,H,int*),closesocket(N),recv(N,char*,int,int),send(N,char*,int,int),select(int,H,H,H,H),setsockopt(N,int,int,H,int);
extern N socket(int,int,int),accept(N,H,H);
static W host[70],client[256],subject[360],nonce[72],state[72],verifier[72],challenge[72],idtoken[32000],issued[256],authurl[4096],redirect[100],code[4096],scope[2048];
static W*auth=L"auth.openai.com",*api=L"api.openai.com",*reg=L"Software\\WoWTermina";
#define HKCU ((H)(N)-2147483647)
static int load(W*k,W*d,U bytes){return RegGetValueW(HKCU,reg,k,2,0,d,&bytes)==0;}
static int save(W*k,W*d){return !RegSetKeyValueW(HKCU,reg,k,1,d,2*(len(d)+1));}
extern U GetLastError(void);
static void phase(int step){
 stage=step;httpCode=netCode=0;PostMessageW(window,0x8002,step,0);
}
// Track high-water marks across refresh, retries and the final request.
// SSE parsing inserts NULs, so never infer the response length after parsing.
static U bodyEnd,requestEnd,rawEnd,jsonEnd;
static void eraseTransfers(){
 clear(body,bodyEnd);clear(json,jsonEnd);
 for(U i=0;i<requestEnd;i++)((volatile char*)request)[i]=0;
 for(U i=0;i<rawEnd;i++)((volatile char*)raw)[i]=0;
 bodyEnd=requestEnd=rawEnd=jsonEnd=0;
}
static int http(W*server,W*path,int post,int bearer){
 H s=0,c=0,r=0;U statusCode=0,size=4,off=0,n,policy=0;int ok=0;
 error=TR(L"Falha de conexão com a OpenAI.",L"Cannot connect to OpenAI.",L"No se pudo conectar a OpenAI.");
 if(bearer&&post){cursor=scan=0;streamed=0;}
 int bytes=post?WideCharToMultiByte(65001,0,body,-1,request,sizeof request,0,0)-1:0;
 if(post){
 U used=len(body)+1;if(used>bodyEnd)bodyEnd=used;
 used=bytes<0?sizeof request:(U)bytes+1;if(used>requestEnd)requestEnd=used;
 }
 if(bytes<0)goto done;
 s=WinHttpOpen(L"WoWTermina/1.1.3",4,0,0,0);if(!s)s=WinHttpOpen(L"WoWTermina/1.1.3",0,0,0,0);if(!s)goto done;
 WinHttpSetTimeouts(s,12000,15000,30000,100000);
 c=WinHttpConnect(s,server,443,0);if(!c)goto done;
 r=WinHttpOpenRequest(c,post?L"POST":L"GET",path,0,0,0,0x800000);if(!r)goto done;
 if(!WinHttpSetOption(r,88,&policy,4))goto done;
 headers[0]=0;if(post)add(headers,bearer?L"Content-Type: application/json\r\nAccept: text/event-stream\r\n":L"Content-Type: application/x-www-form-urlencoded\r\n");
 if(bearer){add(headers,L"Authorization: Bearer ");add(headers,key);add(headers,L"\r\n");}
 if(!WinHttpSendRequest(r,*headers?headers:0,len(headers),post?request:0,bytes,bytes,0)||!WinHttpReceiveResponse(r,0))goto done;
 if(!WinHttpQueryHeaders(r,0x20000013,0,&statusCode,&size,0))goto done;
 httpCode=statusCode;
 if(statusCode!=200){
 error=statusCode==401?TR(L"Sessão expirada. Saia e entre de novo.",L"Session expired. Sign out and back in.",L"Sesión caducada. Sal y vuelve a entrar."):statusCode==429?TR(L"Limite atingido. Veja Limites e aguarde a renovação.",L"Limit reached. Check Usage and wait for reset.",L"Límite alcanzado. Revisa Límites y espera la renovación."):statusCode==403?TR(L"Plano sem permissão para esta operação.",L"Your plan does not allow this action.",L"Tu plan no permite esta acción."):statusCode==400?TR(L"Solicitação recusada. Confira a autorização.",L"Request denied. Check permissions.",L"Solicitud denegada. Revisa los permisos."):TR(L"Serviço indisponível. Tente mais tarde.",L"Service unavailable. Try later.",L"Servicio no disponible. Inténtalo más tarde.");goto done;}
 do{if(off>=MAX-1){error=TR(L"Resposta muito grande. Tente uma pergunta menor.",L"Response too large. Try a shorter question.",L"Respuesta demasiado larga. Prueba una pregunta más corta.");goto done;}if(!WinHttpReadData(r,raw+off,MAX-1-off,&n))goto done;off+=n;if(bearer&&post&&n)partial(off);}while(n);
 raw[off]=0;
 U converted=MultiByteToWideChar(65001,8,raw,off+1,json,MAX);
 ok=converted!=0;
 if(!ok)jsonEnd=MAX;else if(converted>jsonEnd)jsonEnd=converted;
 done:
 if(!ok&&!httpCode)netCode=GetLastError();
 if(off+1>rawEnd)rawEnd=off+1;
 clear(headers,cap(headers));
 if(r)WinHttpCloseHandle(r);if(c)WinHttpCloseHandle(c);if(s)WinHttpCloseHandle(s);
 if(ok)error=0;return ok;
}
static int digest(B*data,U size,B*out){
 H a;if(BCryptOpenAlgorithmProvider(&a,L"SHA256",0,0))return 0;
 int good=!BCryptHash(a,0,0,data,size,out,32);BCryptCloseAlgorithmProvider(a,0);return good;
}
static int encode(B*b,W*s){
 U n=72;if(!CryptBinaryToStringW(b,32,0x40000001,s,&n))return 0;
 for(;*s;s++){if(*s=='+')*s='-';if(*s=='/')*s='_';if(*s=='='){*s=0;break;}}return 1;
}
static int randomText(W*s){B b[32];return !BCryptGenRandom(0,b,32,2)&&encode(b,s);}
static U decode(W*s,int length,B*b,U size){
 static W tmp[33000];if(length<1||length>32000)return 0;
 int i=0;for(;i<length;i++)tmp[i]=s[i]=='-'?'+':s[i]=='_'?'/':s[i];
 while(i%4)tmp[i++]='=';tmp[i]=0;
 return CryptStringToBinaryW(tmp,i,1,b,&size,0,0)?size:0;
}
static int prepare(){
 if(!load(L"Host",host,sizeof host)||len(host)!=45||!prefix(host,L"urn:uuid:")){
 B b[16];if(BCryptGenRandom(0,b,16,2))return 0;b[6]=(b[6]&15)|64;b[8]=(b[8]&63)|128;
 host[0]=0;add(host,L"urn:uuid:");int i=9;
 for(int j=0;j<16;j++){if(j==4||j==6||j==8||j==10)host[i++]='-';
 host[i++]=L"0123456789abcdef"[b[j]>>4];host[i++]=L"0123456789abcdef"[b[j]&15];}host[i]=0;
 if(!save(L"Host",host))return 0;}
 if(!randomText(state)||!randomText(nonce)||!randomText(verifier))return 0;
 B buf[72],hash[32];for(int i=0;i<len(verifier);i++)buf[i]=verifier[i];
 return digest(buf,len(verifier),hash)&&encode(hash,challenge);
}
static int verify(){
 static B sig[1024],blob[1100],buf[33000];static W head[2048],claims[30000],kid[256],mod[1600],exp[40],sub[360];
 int a=0,b;while(idtoken[a]&&idtoken[a]!='.')a++;if(!idtoken[a])return 0;
 b=a+1;while(idtoken[b]&&idtoken[b]!='.')b++;if(!idtoken[b])return 0;
 U n=decode(idtoken,a,buf,sizeof buf);buf[n]=0;
 if(!n||!MultiByteToWideChar(65001,8,(char*)buf,-1,head,cap(head))||!matches(head,L"alg",L"RS256")||!*read(head,"kid",kid))return 0;
 n=decode(idtoken+a+1,b-a-1,buf,sizeof buf);buf[n]=0;
 if(!n||!MultiByteToWideChar(65001,8,(char*)buf,-1,claims,cap(claims)))return 0;
 U sn=decode(idtoken+b+1,len(idtoken+b+1),sig,sizeof sig);if(!sn)return 0;
 B hash[32];for(int i=0;i<b;i++)buf[i]=idtoken[i];if(!digest(buf,b,hash))return 0;
 phase(5);if(!http(auth,L"/.well-known/jwks.json",0,0))return 0;
 phase(6);int found=0;
 for(W*p=first(get(json,L"keys"));*p=='{';p=next(p))if(matches(p,L"kid",kid)){
 if(found++||!matches(p,L"kty",L"RSA")||(*get(p,L"alg")&&!matches(p,L"alg",L"RS256"))||(*get(p,L"use")&&!matches(p,L"use",L"sig")))return 0;
 read(p,"n",mod);read(p,"e",exp);}
 if(!found){error=TR(L"Chave de verificação da OpenAI não localizada.",L"OpenAI verification key not found.",L"No se encontró la clave de verificación de OpenAI.");return 0;}
 U e=decode(exp,len(exp),blob+24,16),m=decode(mod,len(mod),blob+24+e,1024);if(!e||m<256||sn!=m)return 0;
 U*h=(U*)blob;h[0]=0x31415352;h[1]=8*m;h[2]=e;h[3]=m;h[4]=h[5]=0;
 H alg,pub;W*pad=L"SHA256";int valid=0;
 if(BCryptOpenAlgorithmProvider(&alg,L"RSA",0,0))return 0;
 if(!BCryptImportKeyPair(alg,0,L"RSAPUBLICBLOB",&pub,blob,24+e+m,0)){
 valid=!BCryptVerifySignature(pub,&pad,hash,32,sig,sn,2);BCryptDestroyKey(pub);}
 BCryptCloseAlgorithmProvider(alg,0);
 if(!valid){error=TR(L"Assinatura da identidade não confirmada.",L"Identity signature not verified.",L"Firma de identidad sin verificar.");return 0;}
 phase(7);if(!matches(claims,L"iss",L"https://auth.openai.com")||!matches(claims,L"nonce",nonce))return 0;
 if(!matches(claims,L"aud",issued)){
 W*p=first(get(claims,L"aud"));int ok=0;static W aud[256];
 while(*p=='"'){string(p,aud,256);if(eq(aud,issued))ok=1;p=next(p);}
 if(!ok||(*get(claims,L"azp")&&!matches(claims,L"azp",issued)))return 0;}
 W*p=get(claims,L"exp");N expiry=0,now;GetSystemTimeAsFileTime(&now);
 while(*p>='0'&&*p<='9'&&expiry<10000000000LL)expiry=expiry*10+*p++-'0';
 if(expiry<=now/10000000-11644473600LL||!*read(claims,"sub",sub)||(*client&&!eq(sub,subject)))return 0;
 phase(8);if(!save(L"Subject",sub)||!save(L"Client",issued)){error=TR(L"Não foi possível salvar o vínculo local.",L"Could not save account link.",L"No se pudo guardar el vínculo.");return 0;}
 return 1;
}
static void urlpart(W*out,int size,W*s){
 static B bytes[17000];int n=WideCharToMultiByte(65001,0,s,-1,(char*)bytes,sizeof bytes,0,0);
 int i=len(out);for(int j=0;j<n-1&&i+3<size;j++){B c=bytes[j];
 if((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='-'||c=='_'||c=='.'||c=='~')out[i++]=c;
 else{out[i++]='%';out[i++]=L"0123456789ABCDEF"[c>>4];out[i++]=L"0123456789ABCDEF"[c&15];}}out[i]=0;}
#define url(d,s) urlpart(d,cap(d),s)
static void decimal(W*out,U v){W str[16];int i=15;str[i]=0;do{str[--i]='0'+v%10;v/=10;}while(v);append(out,100,str+i);}
static int browser(){
 static B wsa[600];static char packet[16384];
 if(WSAStartup(514,wsa))return 0;
 N s=socket(2,1,6);int ok=0;
 struct{unsigned short fam,port;U addr;N pad;} sa={2,0,0x0100007f,0};int size=16,opt=1;
 if(s==-1||setsockopt(s,65535,-5,&opt,4)||bind(s,&sa,16)||listen(s,4)||getsockname(s,&sa,&size))goto end;
 redirect[0]=0;add(redirect,L"http://127.0.0.1:");decimal(redirect,(sa.port>>8)|((sa.port&255)<<8));add(redirect,L"/auth/callback");
 authurl[0]=0;add(authurl,L"https://auth.openai.com/api/accounts/authorize?response_type=code&client_id=");
 if(*client)url(authurl,client);else add(authurl,L"dynamic_agent_client&agent_name_hint=WoW%20Termina");
 add(authurl,L"&ext_agent_host_id=");url(authurl,host);add(authurl,L"&redirect_uri=");url(authurl,redirect);
 add(authurl,L"&scope=openid%20profile%20email%20offline_access%20resource.invoke%20chatgpt.tokens.use.direct&resource=https%3A%2F%2Fapi.openai.com%2Fv1&state=");
 add(authurl,state);add(authurl,L"&nonce=");add(authurl,nonce);add(authurl,L"&code_challenge_method=S256&code_challenge=");add(authurl,challenge);
 if((N)ShellExecuteW(0,L"open",authurl,0,0,1)<=32)goto end;
 N until=GetTickCount64()+300000;
 while(GetTickCount64()<until){
 struct{U count;N fd[64];}fds;fds.count=1;fds.fd[0]=s;int timeout[2]={1,0};
 int ready=select(0,&fds,0,0,timeout);if(ready<0)break;if(!ready)continue;
 N conn=accept(s,0,0);if(conn==-1)continue;
 int ms=1200,total=0;setsockopt(conn,65535,4102,&ms,4);
 while(total<16382){int n=recv(conn,packet+total,16382-total,0);if(n<=0)break;total+=n;int j=0;while(j<total&&packet[j]!='\n')j++;if(j<total)break;}
 packet[total]=0;char*pre="GET /auth/callback?";int i=0;while(pre[i]&&pre[i]==packet[i])i++;
 W received[100];char*q=packet+i;int valid=!pre[i]&&param(q,"state",received,100)&&eq(received,state);
 if(valid)error=0;
 if(valid&&param(q,"error",received,100)){error=TR(L"Permissão recusada no navegador.",L"Browser permission denied.",L"Permiso denegado en el navegador.");}
 else if(valid&&param(q,"code",code,4096)){
 int got=param(q,"client_id",issued,256);
 if(!got)issued[0]=0;
 if(!got&&*client){issued[0]=0;add(issued,client);}
 ok=*issued&&!eq(issued,L"dynamic_agent_client")&&(!*client||eq(issued,client));}
 if(!valid){
 if(!pre[i])error=TR(L"Retorno de outra tentativa. Use a aba mais recente.",L"Old login attempt. Use the latest tab.",L"Inicio anterior. Usa la pestaña más reciente.");
 char fail[]="HTTP/1.1 400 Bad Request\r\nConnection: close\r\nCache-Control: no-store\r\n\r\nRetorno invalido. Use a aba aberta pela tentativa mais recente.";
 send(conn,fail,sizeof(fail)-1,0);closesocket(conn);continue;
 }
 if(!ok&&!error)error=TR(L"Retorno incompleto. Confira a conta e tente de novo.",L"Incomplete callback. Check account and retry.",L"Respuesta incompleta. Revisa la cuenta y vuelve a intentar.");
 char reply[]="HTTP/1.1 200 OK\r\nContent-Type: text/plain; charset=utf-8\r\nCache-Control: no-store\r\nConnection: close\r\n\r\nRetorno recebido. Confira o resultado no WoW Termina. Esta pagina nao confirma o login.";
 send(conn,reply,sizeof(reply)-1,0);closesocket(conn);if(valid)break;
 }
 end:if(s!=-1)closesocket(s);WSACleanup();return ok;
}
static int connected,loginMode;
#include "session.h"
static int login(){
 phase(1);
 if(!load(L"Client",client,sizeof client)||!load(L"Subject",subject,sizeof subject))client[0]=subject[0]=0;
 if(!prepare()){error=TR(L"Falha ao preparar o login local.",L"Local login setup failed.",L"No se pudo preparar el inicio de sesión.");return 0;}
 phase(2);if(!browser()){if(!error)error=TR(L"Login cancelado, expirado ou retorno inválido.",L"Login canceled, expired or invalid.",L"Inicio de sesión cancelado, caducado o inválido.");return 0;}
 body[0]=0;add(body,L"grant_type=authorization_code&client_id=");url(body,issued);
 add(body,L"&code=");url(body,code);add(body,L"&code_verifier=");url(body,verifier);
 add(body,L"&redirect_uri=");url(body,redirect);add(body,L"&resource=https%3A%2F%2Fapi.openai.com%2Fv1");
 phase(3);if(!http(auth,L"/api/accounts/oauth/token",1,0))return 0;
 phase(4);read(json,"access_token",key);read(json,"id_token",idtoken);read(json,"scope",scope);
 if(!*key||!*idtoken){error=TR(L"Credenciais incompletas na resposta.",L"Incomplete credentials.",L"Credenciales incompletas.");return 0;}
 if(!hasScope(scope,L"chatgpt.tokens.use.direct")){error=TR(L"Uso do plano não autorizado. Confira as permissões.",L"Plan access denied. Check permissions.",L"Acceso al plan denegado. Revisa los permisos.");return 0;}
 for(W*p=key;*p;p++)if(*p<33||*p>126){error=TR(L"Credencial inválida.",L"Invalid credential.",L"Credencial inválida.");return 0;}
 read(json,"refresh_token",renewal);lifetime();
 phase(41);if(!verify()){if(!error)error=TR(L"Não foi possível verificar a identidade. Login interrompido.",L"Identity check failed. Login stopped.",L"Error al verificar la identidad. Inicio cancelado.");return 0;}
 if(!load(L"Client",client,sizeof client)||!load(L"Subject",subject,sizeof subject)){error=TR(L"Falha ao reler vínculo.",L"Cannot read account link.",L"No se pudo leer el vínculo.");return 0;}persist();return 1;
}
static int fetchModels(){
 models=0;phase(9);
 if(!http(api,L"/v1/models",0,1))return 0;
 phase(10);
 if(!catalog()){error=TR(L"Nenhum modelo liberado para esta conta.",L"No models available for this account.",L"No hay modelos disponibles para esta cuenta.");return 0;}return 1;
}
static U worker(H arg){
 error=0;httpCode=0;saveFail=0;
 if(loginMode==4)logout();
 else if(loginMode){
 if(loginMode==1)connected=login();
 if(connected&&(!refresh()||!fetchModels()))connected=keepSession(connected,httpCode);
 if(!connected){clear(key,cap(key));clear(renewal,cap(renewal));}
 clear(idtoken,cap(idtoken));clear(code,cap(code));clear(verifier,cap(verifier));
 }else if(refresh()){
 phase(11);payload();
 if(http(api,L"/v1/responses",1,1)){
 if(!events())error=TR(L"Resposta interrompida. Confira seu plano ou troque o modelo.",L"Response interrupted. Check plan or switch models.",L"Respuesta interrumpida. Revisa tu plan o cambia de modelo.");}
 else if(httpCode==400||httpCode==403||httpCode==422){
 if(withImage)error=TR(L"Modelo recusou imagem com busca. Tente outro modelo.",L"Image with search rejected. Switch models.",L"Imagen con búsqueda rechazada. Cambia de modelo.");
 else error=TR(L"Pesquisa recusada. Tente outro modelo do plano.",L"Search rejected. Try another model.",L"Búsqueda rechazada. Prueba otro modelo.");}}
 if(httpCode==401){connected=0;models=0;discard();clear(key,cap(key));clear(renewal,cap(renewal));}

 eraseTransfers();
 PostMessageW(window,0x8001,0,0);return 0;
}
static int calculated;
static void calc(){
 calculated=1;
 int a[4];W tmp[32],out[160];out[0]=0;
 for(int i=0;i<4;i++){GetWindowTextW(fields[i],tmp,32);a[i]=number(tmp);}
 if(a[0]<0||a[1]<0||a[2]<0||a[2]>10000||a[3]<=0){SetWindowTextW(result,TR(L"Confira valores, taxa e duração.",L"Check values, fee and duration.",L"Revisa valores, comisión y duración."));return;}
 N net=((N)a[0]*(10000-a[2])+5000)/10000-a[1];money(out,net);add(out,TR(L" g líquidos    /    ",L" g net    /    ",L" g netos    /    "));money(out,net*6000/a[3]);add(out,TR(L" g por hora",L" g per hour",L" g por hora"));SetWindowTextW(result,out);
}
extern B image[],iconData[],iconEnd[];
#include "ui.h"
#endif
