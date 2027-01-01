// Only numeric routing data is visible to SQLite. Each payload is DPAPI protected.
extern int sqlite3_open16(const void*,H*),sqlite3_close(H),sqlite3_prepare_v2(H,const char*,int,H*,H),sqlite3_step(H),sqlite3_finalize(H),sqlite3_bind_int(H,int,int),sqlite3_bind_blob(H,int,const void*,int,H),sqlite3_column_int(H,int),sqlite3_column_bytes(H,int);
extern const void* sqlite3_column_blob(H,int);
static H db;
static int who,thread,dirty,storeError;
static W dbFile[520],backupFile[540];
typedef struct{W title[96];} Title;
typedef struct{int guide,locale,face,image;W date[24],q[5002],a[8200],refs[27232];} Turn;
static Turn turn;
static Title title;
static void copyW(W*d,int n,const W*s){d[0]=0;append(d,n,s);}
#define COPY(d,s) copyW(d,cap(d),s)
static H query(const char*sql,int a,int b){
 H st=0;if(!db||sqlite3_prepare_v2(db,sql,-1,&st,0))return 0;
 sqlite3_bind_int(st,1,a);sqlite3_bind_int(st,2,b);return st;
}
static int run(const char*sql,int a,int b){
 H st=query(sql,a,b);if(!st)return 0;int ok=sqlite3_step(st)==101;sqlite3_finalize(st);return ok;
}
static int scalar(const char*sql,int a,int b){
 H st=query(sql,a,b);if(!st)return 0;int id=sqlite3_step(st)==100?sqlite3_column_int(st,0):0;sqlite3_finalize(st);return id;
}
static int schema(){
 if(scalar("pragma user_version",0,0)>1)return 0;
 return run("pragma secure_delete=on",0,0) /* pragma can return a row */ || scalar("pragma secure_delete",0,0);
}
static int initJournal(W*path){
 if(sqlite3_open16(path,&db)||!schema()||!run("begin immediate",0,0)||
 !run("create table if not exists diary(id integer primary key autoincrement,kind integer,h integer,c integer,data blob)",0,0)||
 !run("create index if not exists diary_character on diary(h,kind,id)",0,0)||
 !run("create index if not exists diary_chat on diary(h,c,kind,id)",0,0)||
 !run("pragma user_version=1",0,0)||!run("commit",0,0)){
 if(db)sqlite3_close(db);db=0;return 0;}return 1;
}
static int readData(H st,H dst,int max){
 const B*blob=sqlite3_column_blob(st,1);int n=sqlite3_column_bytes(st,1);
 if(!blob||n<1||n>max+2048)return 0;
 Blob in={n,(B*)blob},plain={0};if(!CryptUnprotectData(&in,0,0,0,0,1,&plain))return 0;
 int ok=plain.size<=max&&!(plain.size%2);
 if(ok){clear(dst,max/2);for(U i=0;i<plain.size;i++)((B*)dst)[i]=plain.data[i];}
 clear((W*)plain.data,plain.size/2);LocalFree(plain.data);return ok;
}
static int writeData(int id,int kind,int h,int c,H src,int size){
 if(!db||temporary)return 0;
 Blob in={size,src},out={0};int ok=0;
 if(!CryptProtectData(&in,L"WoW Termina",0,0,0,1,&out))return 0;
 H st=query(id?"update diary set data=?3 where id=?1":"insert into diary(kind,h,c,data) values(?4,?1,?2,?3)",id?id:h,c);
 if(st){
 if(!id)sqlite3_bind_int(st,4,kind);
 if(!sqlite3_bind_blob(st,3,out.data,out.size,0)&&sqlite3_step(st)==101)ok=id?id:scalar("select last_insert_rowid()",0,0);
 sqlite3_finalize(st);}
 LocalFree(out.data);return ok;
}
static int saveHero(){
 if(!db||temporary)return 0;
 int id=writeData(who,1,0,0,&hero,sizeof hero);if(id)who=id;
 return id;
}
static int loadHero(int id){
 static Hero tmp;H st=query("select id,data from diary where kind=1 and id=?1",id,0);
 if(!st)return 0;
 int ok=sqlite3_step(st)==100&&readData(st,&tmp,sizeof tmp);sqlite3_finalize(st);
 if(!ok||(U)tmp.guide>=4||(U)tmp.style>=4||(U)tmp.depth>=3||(U)tmp.motion>=3)return 0;
 tmp.name[119]=tmp.info[3001]=tmp.memo[1199]=0;
 for(U i=0;i<sizeof hero;i++)((B*)&hero)[i]=((B*)&tmp)[i];
 clear((W*)&tmp,sizeof tmp/2);who=id;return 1;
}
static int deleteDiary(int all){
 if(!db||temporary||!who||(!thread&&!all))return 0;
 if(!run("begin immediate",0,0))return 0;
 int ok=run(all?"delete from diary where h=?1 or (kind=1 and id=?1)":"delete from diary where h=?1 and (c=?2 or id=?2)",who,thread);
 if(ok&&run("commit",0,0))return 1;
 run("rollback",0,0);return 0;
}
static int writeTurn(int existing){
 if(temporary||!db||!who)return 0;
 if(!run("begin immediate",0,0))return 0;
 int id=thread;
 if(!id){COPY(title.title,turn.q);id=writeData(0,2,who,0,&title,sizeof title);}
 int row=id?writeData(existing,3,who,id,&turn,offsetof(Turn,refs)+(len(turn.refs)+1)*2):0;
 if(row&&run("commit",0,0)){thread=id;return row;}
 run("rollback",0,0);return 0;
}
static int latest(){return scalar("select c from diary where kind=3 and h=?1 order by id desc limit 1",who,0);}
#ifndef DIARY_TEST
extern int SHGetFolderPathW(H,int,H,U,W*),CopyFileW(W*,W*,int);
static void closeJournal(){
 if(db)sqlite3_close(db);db=0;who=thread=temporary=dirty=storeError=0;
 clear((W*)&hero,sizeof hero/2);clear((W*)&turn,sizeof turn/2);clear((W*)&title,sizeof title/2);
 previousGoal[0]=dbFile[0]=backupFile[0]=0;
}
static int openJournal(){
 B hash[32];if(!*subject||!digest((B*)subject,len(subject)*2,hash)||SHGetFolderPathW(0,28,0,0,dbFile))return 0;
 add(dbFile,L"\\WoWTermina");CreateDirectoryW(dbFile,0);add(dbFile,L"\\Data");CreateDirectoryW(dbFile,0);add(dbFile,L"\\");
 W hex[]=L"0123456789abcdef";
 for(int i=0;i<24;i++){W t[3]={hex[hash[i]>>4],hex[hash[i]&15],0};add(dbFile,t);}
 add(dbFile,L".sqlite");COPY(backupFile,dbFile);add(backupFile,L".bak");
 return initJournal(dbFile);
}
#endif
