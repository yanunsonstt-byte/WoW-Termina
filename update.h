// Separate public GitHub client: no OAuth data, profile or chat headers.
#define CURRENT L"1.1.3"
#define PROJECT L"/yanunsonstt-byte/WoW-Termina"
#define LIMIT_SETUP (16*1024*1024)
typedef struct {N version;U size;W tag[32],path[240],hash[80],notes[720];} Release;
static Release offer;
static N versionCode(const W*s){
 N n=0;
 for(int i=0;i<3;i++){
  if(*s<'0'||*s>'9'||(*s=='0'&&s[1]>='0'&&s[1]<='9'))return -1;
  int part=0;
  while(*s>='0'&&*s<='9'){part=part*10+*s++-'0';if(part>=100000)return -1;}
  n=n*100000+part;
  if(i<2&&*s++!='.')return -1;
 }
 return *s?-1:n;
}
static int validHash(W*h){
 if(len(h)!=71||!prefix(h,L"sha256:"))return 0;
 for(int i=7;i<71;i++)if(h[i]>127||hx((char)h[i])<0)return 0;
 return 1;
}
static int hashOK(unsigned char*bytes,W*h){
 if(!validHash(h))return 0;
 for(int i=0;i<32;i++)if(bytes[i]!=hx(h[7+i*2])*16+hx(h[8+i*2]))return 0;
 return 1;
}
static int selectRelease(W*data){
 offer.version=versionCode(CURRENT);
 int found=0;
 for(W*p=first(data);*p=='{';p=next(p)){
  W tag[32],file[96]={0};
  if(!prefix(get(p,L"draft"),L"false")||*read(p,"tag_name",tag)!='v')continue;
  N v=versionCode(tag+1);if(v<=offer.version)continue;
  add(file,L"WoW-Termina-Setup-");add(file,tag+1);add(file,L".exe");
  for(W*q=first(get(p,L"assets"));*q=='{';q=next(q)){
   W hash[80];
   if(!matches(q,L"name",file)||!matches(q,L"state",L"uploaded")||!validHash(read(q,"digest",hash)))continue;
   N size=0;W*z=get(q,L"size");while(*z>='0'&&*z<='9'&&size<=LIMIT_SETUP)size=size*10+*z++-'0';
   if(size<1024||size>LIMIT_SETUP)continue;
   offer.version=v;offer.size=size;offer.tag[0]=offer.hash[0]=offer.path[0]=0;
   add(offer.tag,tag);add(offer.hash,hash);add(offer.path,PROJECT L"/releases/download/");
   add(offer.path,tag);add(offer.path,L"/");add(offer.path,file);
   offer.notes[0]=0;string(get(p,L"body"),offer.notes,cap(offer.notes));found=1;break;
  }
 }
 return found;
}
#ifndef SIM
extern U GetTempPathW(U,W*);
extern int CreateDirectoryW(W*,H),WriteFile(H,H,U,U*,H),DeleteFileW(W*),RemoveDirectoryW(W*),FlushFileBuffers(H);
static B download[LIMIT_SETUP+1];
static W metadata[1048577],setupDir[260],setupPath[260];
static int pendingUpdate,installing;
static U githubGet(int binary){
 H s=WinHttpOpen(L"WoW-Termina-Updater/" CURRENT,4,0,0,0),c=0,r=0;
 U n=0,got=0,code=0,sz=4,policy=binary?1:0,limit=binary?offer.size:1048576;
 if(!s)return 0;
 WinHttpSetTimeouts(s,5000,5000,8000,binary?30000:8000);
 c=WinHttpConnect(s,binary?L"github.com":L"api.github.com",443,0);if(!c)goto out;
 r=WinHttpOpenRequest(c,L"GET",binary?offer.path:L"/repos" PROJECT L"/releases?per_page=30",0,0,0,0x800000);
 if(!r||!WinHttpSetOption(r,88,&policy,4)||!WinHttpSendRequest(r,0,0,0,0,0,0)||!WinHttpReceiveResponse(r,0))goto out;
 if(!WinHttpQueryHeaders(r,0x20000013,0,&code,&sz,0)||code!=200)goto out;
 for(;;){
  if(!WinHttpReadData(r,download+n,limit+1-n,&got)){n=0;break;}
  if(!got)break;
  n+=got;if(n>limit){n=0;break;}
 }
out:
 if(r)WinHttpCloseHandle(r);if(c)WinHttpCloseHandle(c);WinHttpCloseHandle(s);return n;
}
static U checkRelease(H unused){
 U n=githubGet(0);if(!n)return 0;
 int chars=MultiByteToWideChar(65001,8,(char*)download,n,metadata,1048576);
 metadata[chars]=0;
 if(chars&&selectRelease(metadata))PostMessageW(window,0x8020,0,0);
 return 0;
}
static int stageInstaller(){
 B sha[32],random[12];U n=githubGet(1),written=0;
 if(n!=offer.size||download[0]!='M'||download[1]!='Z'||!digest(download,n,sha)||!hashOK(sha,offer.hash))return 0;
 U t=GetTempPathW(260,setupDir);
 if(!t||t>190||BCryptGenRandom(0,random,12,2))return 0;
 add(setupDir,L"Termina-");
 for(int i=0;i<12;i++){W h[3]={L"0123456789abcdef"[random[i]>>4],L"0123456789abcdef"[random[i]&15],0};add(setupDir,h);}
 if(!CreateDirectoryW(setupDir,0))return 0;
 setupPath[0]=0;add(setupPath,setupDir);add(setupPath,L"\\Setup.exe");
 H f=CreateFileW(setupPath,0x40000000,0,0,1,128,0);
 if((N)f==-1){RemoveDirectoryW(setupDir);return 0;}
 int ok=WriteFile(f,download,n,&written,0)&&written==n&&FlushFileBuffers(f);CloseHandle(f);
 return ok;
}
static U downloadRelease(H unused){
 int ok=stageInstaller();PostMessageW(window,0x8021,ok,0);return 0;
}
static int runInstaller(){
 B sha[32];U high=0,n=0;
 H f=CreateFileW(setupPath,0x80000000,1,0,3,128,0);if((N)f==-1)return 0;
 int ok=GetFileSize(f,&high)==offer.size&&!high&&ReadFile(f,download,offer.size,&n,0)&&n==offer.size&&digest(download,n,sha)&&hashOK(sha,offer.hash);
 if(ok)ok=(N)ShellExecuteW(window,L"open",setupPath,L"/S /UPDATE",setupDir,1)>32;
 CloseHandle(f);return ok;
}
#endif
