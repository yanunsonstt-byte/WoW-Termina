typedef struct{U size;B*data;}Blob;
extern int CryptProtectData(Blob*,W*,H,H,H,U,Blob*),CryptUnprotectData(Blob*,H,H,H,H,U,Blob*),RegDeleteKeyValueW(H,W*,W*);
extern H LocalFree(H);
extern void Sleep(U);
static W renewal[32768],newRenewal[32768];
static int keep,saveFail,revFail;
static N expires;
static N nowSec(){N t;GetSystemTimeAsFileTime(&t);return t/10000000-11644473600LL;}
static void discard(){RegDeleteKeyValueW(HKCU,reg,L"Session4");}
static struct {W account[360],app[256],credential[32768],renew[32768];N until;} record;
static void persist(){
 if(!keep){discard();return;}
 Blob in={sizeof record,(B*)&record},out={0};
 record.until=expires;add(record.account,subject);add(record.app,client);add(record.credential,key);add(record.renew,renewal);
 saveFail=1;
 if(CryptProtectData(&in,L"WoW Termina",0,0,0,1,&out)){
 saveFail=!!RegSetKeyValueW(HKCU,reg,L"Session4",3,out.data,out.size);LocalFree(out.data);}
 if(saveFail)discard();
 clear((W*)&record,sizeof record/2);
}
static int restore(){
 static B encrypted[160000];U size=sizeof encrypted;Blob out={0};
 if(!load(L"Client",client,sizeof client)||!load(L"Subject",subject,sizeof subject)||!*client||!*subject)return 0;
 if(RegGetValueW(HKCU,reg,L"Session4",8,0,encrypted,&size))return 0;
 Blob in={size,encrypted};if(!CryptUnprotectData(&in,0,0,0,0,1,&out))return 0;
 int ok=0;
 if(out.size==sizeof record){
 for(U i=0;i<sizeof record;i++)((B*)&record)[i]=out.data[i];
 if(eq(record.account,subject)&&eq(record.app,client)&&*record.credential){
 key[0]=renewal[0]=0;add(key,record.credential);add(renewal,record.renew);expires=record.until;ok=1;}
 clear((W*)&record,sizeof record/2);}
 clear((W*)out.data,out.size/2);LocalFree(out.data);return ok;
}
static void lifetime(){W*p=get(json,L"expires_in");int t=0;while(*p>='0'&&*p<='9'&&t<10000000)t=t*10+*p++-'0';expires=nowSec()+(t?t:1800);}
static int refresh(){
 if(expires>nowSec()+90)return 1;
 phase(12);
 if(!*renewal){error=TR(L"Sessão expirada. Entre novamente.",L"Session expired. Sign in again.",L"Sesión caducada. Vuelve a entrar.");httpCode=401;return 0;}
 body[0]=0;add(body,L"grant_type=refresh_token&client_id=");url(body,client);add(body,L"&refresh_token=");url(body,renewal);add(body,L"&resource=https%3A%2F%2Fapi.openai.com%2Fv1");
 if(!http(auth,L"/api/accounts/oauth/token",1,0)){if(httpCode==400)httpCode=401;return 0;}
 read(json,"scope",scope);read(json,"access_token",key);
 if(!*key||(*scope&&!hasScope(scope,L"chatgpt.tokens.use.direct"))){httpCode=401;error=TR(L"Renove a permissão do plano.",L"Renew plan permission.",L"Renueva el permiso del plan.");return 0;}
 for(W*p=key;*p;p++)if(*p<33||*p>126){httpCode=401;error=TR(L"Token inválido.",L"Invalid token.",L"Token inválido.");return 0;}
 if(*read(json,"refresh_token",newRenewal)){clear(renewal,cap(renewal));add(renewal,newRenewal);clear(newRenewal,cap(newRenewal));}
 lifetime();persist();return 1;
}
static void logout(){
 phase(13);discard();revFail=0;
 if(*renewal){
 body[0]=0;add(body,L"token_type_hint=refresh_token&client_id=");url(body,client);add(body,L"&token=");url(body,renewal);
 if(!http(auth,L"/api/accounts/oauth/revoke",1,0)){if(!httpCode||httpCode>=500){Sleep(700);revFail=!http(auth,L"/api/accounts/oauth/revoke",1,0);}else revFail=1;}}
 clear(key,cap(key));clear(renewal,cap(renewal));error=0;connected=models=0;
}
