#define SIM
#include "main.c"
typedef unsigned char B;
#include <assert.h>
#include <string.h>
static W subject[360],client[256],scope[2048],*reg=L"",*auth=L"";
static int connected,mode;
static B mock[150000];static int sz;
#define HKCU ((H)0)
static int load(W*k,W*d,U n){return 1;}
static int RegGetValueW(H a,W*b,W*c,U d,H e,H out,U*n){if(!sz)return 1;memcpy(out,mock,sz);*n=sz;return 0;}
static int RegSetKeyValueW(H a,W*b,W*c,U d,H in,U n){sz=n;memcpy(mock,in,n);return 0;}
static void GetSystemTimeAsFileTime(N*n){*n=134000000000000000LL;}
static void phase(int i){}
#define url(d,s) add(d,s)
static int http(W*a,W*b,int c,int d){json[0]=0;add(json,L"{\"access_token\":\"test_token\",\"refresh_token\":\"next_token\",\"expires_in\":3600}");return 1;}
#include "session.h"
int CryptProtectData(Blob*in,W*b,H c,H d,H e,U f,Blob*out){*out=*in;return 1;}
int CryptUnprotectData(Blob*in,H b,H c,H d,H e,U f,Blob*out){*out=*in;return 1;}
int RegDeleteKeyValueW(H a,W*b,W*c){sz=0;return 0;}
H LocalFree(H h){return 0;}
void Sleep(U t){}
int main(){
 add(subject,L"test-sub");add(client,L"test-id");add(key,L"test-access");add(renewal,L"test-refresh");
 keep=1;persist();clear(key,cap(key));clear(renewal,cap(renewal));assert(restore()&&eq(key,L"test-access"));
 assert(refresh()&&eq(key,L"test_token")&&eq(renewal,L"next_token"));
 key[0]=0;assert(restore()&&eq(key,L"test_token"));
 subject[0]='X';assert(!restore());logout();assert(!sz&&!*key&&!*renewal);return 0;
}
