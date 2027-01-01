#define SIM
#define DIARY_TEST
#include "main.c"
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned char B;
typedef struct{U size;B*data;}Blob;
// Storage tests use a copying double. Real DPAPI is exercised on Windows.
static int protect(Blob*i,Blob*o){o->data=malloc(i->size);memcpy(o->data,i->data,i->size);o->size=i->size;return 1;}
#define CryptProtectData(i,a,b,c,d,e,o) protect(i,o)
#define CryptUnprotectData(i,a,b,c,d,e,o) protect(i,o)
#define LocalFree free
#include "journal.h"
int main(){
 assert(!initJournal(L"nonexistent-subfolder-for-tests/file.sqlite"));remove("test-journal.db");assert(initJournal(L"test-journal.db"));
 COPY(hero.name,L"A");COPY(hero.info,L"Nível=32");int a=saveHero();assert(a);
 assert(proposed(L"Subi quatro níveis",hero.info)==36);
 assert(reaction(L"Consegui!")==6&&reaction(L"Quase consegui")==5&&reaction(L"Não consegui")==5);
 COPY(turn.q,L"Question");int row=writeTurn(0);assert(row);
 COPY(turn.a,L"Answer");assert(writeTurn(row)==row);
 int t=thread;assert(latest()==t);
 temporary=1;assert(!writeTurn(0)&&!saveHero());temporary=0;
 who=thread=0;COPY(hero.name,L"B");assert(saveHero()&&who!=a&&!latest());
 sqlite3_close(db);db=0;assert(initJournal(L"test-journal.db"));assert(loadHero(a)&&eq(hero.name,L"A"));
 thread=latest();assert(thread==t);H st=query("select id,data from diary where c=?1",thread,0);
 assert(st&&sqlite3_step(st)==100&&readData(st,&turn,sizeof turn)&&eq(turn.a,L"Answer"));sqlite3_finalize(st);
 assert(deleteDiary(0)&&!latest());assert(deleteDiary(1)&&!loadHero(a));
 sqlite3_close(db);remove("test-journal.db");
}
