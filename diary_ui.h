static void identity(W*s,W*d){
 W*n=locate(s,L"Nome=");if(!n)n=locate(s,L"Name=");if(!n)n=locate(s,L"Nombre=");
 W*r=locate(s,L"Reino=");if(!r)r=locate(s,L"Realm=");
 int i=0;d[0]=0;if(!n)return;
 for(W*p=locate(n,L"=")+1;*p&&*p!='|'&&i<55;p++)d[i++]=*p;
 while(i&&d[i-1]==' ')i--;
 if(r){d[i++]=' ';d[i++]='-';d[i++]=' ';for(W*p=r+6;*p&&*p!='|'&&i<119;p++)d[i++]=*p;}
 while(i&&d[i-1]==' ')i--;d[i]=0;
}
static void importLabel(W*s){W label[120];identity(s,label);if(*label)SetWindowTextW(ui[41],label);}
static int wrongProfile(){
 W old[120],now[120];identity(hero.info,old);identity(profile,now);
 if(*old&&*now&&!eq(old,now)){
 openPage(1);importLabel(profile);tip(TR(L"Outro personagem detectado. Crie ou troque de perfil.",L"Different character. Create or switch profile.",L"Otro personaje. Crea o cambia de perfil."));return 1;}
 return 0;
}
static int confirm(W*s){return MessageBoxW(window,s,L"WoW Termina",0x124)==6;}
static void issue(){
 storeError=1;tip(TR(L"Falha no diário. Os dados podem não ter sido salvos.",L"Journal error. Data may not have been saved.",L"Error de diario. Puede que los datos no se hayan guardado."));
}
static void resetChat(){
 count=0;activeRow=thread=0;clear(history[0],8*8200);SetWindowTextW(ask,L"");attachmentOff();intro();showMood(1);
}
static void summarize(){
 static W msg[5500];COPY(msg,hero.name);
 add(msg,L"\r\n\r\n");add(msg,hero.info);
 if(!hero.noMemo){
 add(msg,TR(L"\r\n\r\nNotas pessoais\r\n",L"\r\n\r\nPersonal notes\r\n",L"\r\n\r\nNotas personales\r\n"));add(msg,hero.memo);
 add(msg,TR(L"\r\n\r\nDe outra conversa\r\n",L"\r\n\r\nFrom another chat\r\n",L"\r\n\r\nDe otro chat\r\n"));add(msg,previousGoal);
 }else add(msg,TR(L"\r\nMemória pausada",L"\r\nMemory paused",L"\r\nMemoria en pausa"));
 MessageBoxW(window,msg,L"WoW Termina",0);
}
static void collectGoal(){
 previousGoal[0]=0;
 if(!db||!who||hero.noMemo||temporary)return;
 H st=query("select id,data from diary where kind=3 and h=?1 and c<>?2 order by id desc limit 1",who,thread);
 if(st){if(sqlite3_step(st)==100&&readData(st,&turn,sizeof turn)){
 COPY(previousGoal,turn.date);add(previousGoal,L" · ");add(previousGoal,guides[turn.guide&3]);
 add(previousGoal,turn.face==6?TR(L" · Conquista · ",L" · Progress · ",L" · Logro · "):turn.face==5||turn.face==2?TR(L" · Dificuldade · ",L" · Difficulty · ",L" · Dificultad · "):TR(L" · Assunto · ",L" · Topic · ",L" · Tema · "));
 add(previousGoal,turn.q);}sqlite3_finalize(st);}
}
static void updateName(){
 static W buf[150];buf[0]=0;
 add(buf,TR(L"Histórico",L"History",L"Historial"));
 SetWindowTextW(ui[36],buf);InvalidateRect(ui[35],0,1);if(ready)InvalidateRect(window,0,0);
}
static void stamp(W*d){
 unsigned short t[8];GetLocalTime(t);
 int idx[]={0,1,3,4,5},j=0;
 for(int i=0;i<5;i++){int a=t[idx[i]];if(i)d[j++]=i<3?'-':i==3?' ':':';
 if(!i){d[j++]='0'+a/1000;d[j++]='0'+a/100%10;}d[j++]='0'+a/10%10;d[j++]='0'+a%10;}d[j]=0;
}
static void caption(int person,int image){
 put(image?TR(L"VOCÊ · IMAGEM\r\n",L"YOU · IMAGE\r\n",L"TÚ · IMAGEN\r\n"):TR(L"VOCÊ\r\n",L"YOU\r\n",L"TÚ\r\n"),MINT,1);
 put(question,INK,0);put(L"\r\n\r\n",INK,0);put(guides[person],GOLD,1);put(L"\r\n",INK,0);
}
static void replay(int id){
 resetChat();thread=id;collectGoal();if(!thread)return;
 H st=query("select id,data from diary where h=?1 and c=?2 and kind=3 order by id",who,thread);
 if(!st){issue();return;}
 replaying=1;if(!page)SendMessageW(chat,207,0,0);
 int rc;while((rc=sqlite3_step(st))==100){
 if(!readData(st,&turn,sizeof turn)||(U)turn.guide>3){issue();break;}
 if(welcome){SetWindowTextW(chat,L"");welcome=0;}
 COPY(question,turn.q);COPY(answer,turn.a);
 put(turn.date,DIM,0);put(L"\r\n",DIM,0);caption(turn.guide,turn.image);
 if(*answer){remember();put(answer,INK,0);}else put(TR(L"Resposta interrompida",L"Interrupted",L"Interrumpida"),DIM,0);
 put(L"\r\n",INK,0);put(turn.refs,MINT,0);put(L"\r\n",INK,0);
 }
 sqlite3_finalize(st);replaying=0;
 SendMessageW(chat,183,0,0);if(!page)SendMessageW(chat,207,1,0);
 InvalidateRect(chat,0,0);if(rc!=101)issue();showMood(0);
}
static void switchHero(int id){
 if(!loadHero(id)){issue();return;}
 temporary=0;SetWindowTextW(prof,hero.info);replay(latest());openPage(0);updateName();
}
static void beginJournal(){
 if(db||!connected)return;
 if(!openJournal()){issue();return;}
 int id=scalar("select h from diary where kind=3 order by id desc limit 1",0,0);
 if(!id)id=scalar("select max(id) from diary where kind=1",0,0);
 if(id)switchHero(id);else if(!firstPick){firstPick=1;openPage(2);}
}
static void levelCheck(){
 if(!who||temporary)return;
 static W msg[420],tmp[3002];W *old=levelStart(hero.info),*nw=levelStart(profile);
 if(old&&nw&&digits(old)!=digits(nw)&&!confirm(TR(L"Usar o novo nível do perfil?",L"Use the new profile level?",L"¿Usar el nivel del perfil?"))){COPY(profile,hero.info);SetWindowTextW(prof,profile);}
 int n=proposed(question,profile);if(n){
 COPY(msg,TR(L"Atualizar nível para ",L"Change level to ",L"¿Cambiar nivel a "));W num[100]={0};decimal(num,n);add(msg,num);add(msg,L"?");
 if(confirm(msg)){
 W*p=levelStart(profile);if(p){tmp[0]=0;append(tmp,(int)(p-profile)+1,profile);while(*p>='0'&&*p<='9')p++;add(tmp,num);add(tmp,p);COPY(profile,tmp);}
 else{add(profile,L" | Level=");add(profile,num);}
 SetWindowTextW(prof,profile);}
 }
 if(!eq(hero.info,profile)){COPY(hero.info,profile);if(!saveHero())issue();}
}
static void recordStart(){
 activeRow=0;storeError=0;
 if(!who||!db||temporary)return;
 levelCheck();clear((W*)&turn,sizeof turn/2);turn.guide=hero.guide;turn.locale=lang;turn.image=withImage;stamp(turn.date);COPY(turn.q,question);
 activeRow=writeTurn(0);if(!activeRow)issue();
}
static void recordEnd(){
 if(activeRow){
 COPY(turn.a,answer);turn.face=reaction(question);
 for(int i=0;i<linkCount;i++){add(turn.refs,urls[i]);add(turn.refs,L"\r\n");}
 if(!writeTurn(activeRow))issue();activeRow=0;}
}
static int matchChat(int id,W*filter){
 H st=query("select id,data from diary where h=?1 and c=?2",who,id);int ok=0;
 if(st){while(sqlite3_step(st)==100)if(readData(st,&turn,sizeof turn)&&(locate(turn.q,filter)||locate(turn.a,filter))){ok=1;break;}sqlite3_finalize(st);}return ok;
}
static void chooseEntry(int character){
 W filter[96]={0};int ids[100];int n=0;
 if(!character)GetWindowTextW(ui[48],filter,96);
 H st=query(character?"select id,data from diary where kind=1 order by id desc":"select id,data from diary where h=?1 and kind=2 order by id desc",who,0);
 if(!st){issue();return;}H menu=CreatePopupMenu();static Hero entry;W lab[120];
 while(n<100&&sqlite3_step(st)==100){
 int id=sqlite3_column_int(st,0);if(character){if(!readData(st,&entry,sizeof entry))continue;COPY(lab,entry.name);}
 else{if(!readData(st,&title,sizeof title))continue;COPY(lab,title.title);if(*filter&&!locate(lab,filter)&&!matchChat(id,filter))continue;}
 for(int i=0;lab[i];i++)if(lab[i]<32||lab[i]=='&')lab[i]=' ';
 ids[n]=id;++n;AppendMenuW(menu,id==(character?who:thread)?8:0,n,lab);}
 sqlite3_finalize(st);clear((W*)&entry,sizeof entry/2);
 Rect r;GetWindowRect(ui[character?43:49],&r);
 int k=n?TrackPopupMenu(menu,0x180,r.l,r.b,0,window,0):0;DestroyMenu(menu);
 if(!n)tip(TR(L"Nenhum resultado.",L"No results.",L"Sin resultados."));
 if(k>0&&k<=n){if(character)switchHero(ids[k-1]);else{replay(ids[k-1]);openPage(0);}}
}
static int writeText(H f,W*s){
 static char buf[120000];U wrote;int size=WideCharToMultiByte(65001,0,s,-1,buf,sizeof buf,0,0);
 return size>0&&WriteFile(f,buf,size-1,&wrote,0)&&wrote==size-1&&WriteFile(f,"\r\n",2,&wrote,0)&&wrote==2;
}
extern int MoveFileExW(W*,W*,U);
static void exportDiary(){
 if(!thread||!confirm(TR(L"Exportar texto sem proteção? Pode conter dados pessoais.",L"Export plaintext? It may contain private data.",L"¿Exportar texto sin proteger? Puede incluir datos personales.")))return;
 Dialog d={0};static W path[520];COPY(path,L"Termina.txt");d.size=sizeof d;d.owner=window;d.file=path;d.max=520;d.flags=0x80a;d.def=L"txt";d.filter=L"Text\0*.txt\0";
 if(!GetSaveFileNameW(&d))return;
 static W temp[540];COPY(temp,path);add(temp,L".termina.tmp");
 H f=CreateFileW(temp,0x40000000,0,0,1,128,0);if((N)f==-1){issue();return;}
 H st=query("select id,data from diary where h=?1 and c=?2 order by id",who,thread);int ok=!!st;
 if(st){int rc=0;while(ok&&(rc=sqlite3_step(st))==100)ok=readData(st,&turn,sizeof turn)&&(U)turn.guide<4&&writeText(f,turn.date)&&writeText(f,turn.q)&&writeText(f,guides[turn.guide])&&writeText(f,turn.a)&&writeText(f,turn.refs);if(rc!=101)ok=0;sqlite3_finalize(st);}
 if(!CloseHandle(f)||!ok||!MoveFileExW(temp,path,9)){DeleteFileW(temp);issue();}else tip(TR(L"Exportado.",L"Exported.",L"Exportado."));
}

static void snapshot(int restore){
 if(!confirm(restore?TR(L"Substituir o diário desta conta pelo backup?",L"Replace this account's journal with the backup?",L"¿Reemplazar el diario con la copia?"):TR(L"Salvar backup local protegido do diário desta conta?",L"Save an encrypted backup for this account?",L"¿Guardar una copia protegida?")))return;
 static W stage[560];COPY(stage,dbFile);add(stage,L".tmp");
 if(!CopyFileW(restore?backupFile:dbFile,stage,0)){issue();return;}
 if(!restore){if(!MoveFileExW(stage,backupFile,9)){DeleteFileW(stage);issue();return;}}
 else{
 H old=db;db=0;int ok=initJournal(stage)&&scalar("select count(*)+1 from diary",0,0)>0;
 if(db)sqlite3_close(db);db=old;
 if(!ok){DeleteFileW(stage);issue();return;}
 sqlite3_close(db);db=0;
 if(!MoveFileExW(stage,dbFile,9)){DeleteFileW(stage);initJournal(dbFile);issue();return;}
 closeJournal();resetChat();SetWindowTextW(prof,L"");openPage(0);beginJournal();}
 tip(TR(L"Operação concluída.",L"Done.",L"Listo."));
}
static void extra(int id){
 static W label[120];label[0]=0;
 if(id==35){openPage(page==2?0:2);return;}
 if(id==37){infoModel();return;}
 if(id==54){openPage(0);return;}
 if(id>=58&&id<=61){selected=id-58;previewLabels();return;}
 if(id>=62&&id<=65){
 if(id==62)preview.style=(preview.style+1)%4;
 if(id==63)preview.depth=(preview.depth+1)%3;
 if(id==64)preview.motion=(preview.motion+1)%3;
 if(id==65)preview.quiet=!preview.quiet;previewLabels();return;}
 if(id==66){
 firstPick=1;hero.guide=selected;hero.style=preview.style;hero.depth=preview.depth;hero.motion=preview.motion;hero.quiet=preview.quiet;
 if(who&&!temporary&&!saveHero())issue();
 openPage(0);showMood(1);if(welcome)intro();if(db&&!who&&!temporary)openPage(1);return;}
 if(!connected||!db){tip(TR(L"Entre para abrir o diário local.",L"Sign in to open your local journal.",L"Inicia sesión para abrir tu diario."));return;}
 if(id==38){
 int before=temporary;temporary=!temporary;
 if(before&&who)switchHero(who);else{resetChat();SetWindowTextW(prof,L"");openPage(0);}
 updateName();tip(temporary?TR(L"Temporário. Sem gravação ou memória.",L"Private. No saving or memory.",L"Temporal. Sin historial ni memoria."):TR(L"Diário ativo.",L"Journal active.",L"Diario activo."));return;}
 if(temporary){tip(TR(L"Encerre o modo temporário primeiro.",L"Exit private mode first.",L"Sal del modo temporal."));return;}
 if(id==36){openPage(page==1?0:1);if(!who&&page==1){GetWindowTextW(prof,profile,cap(profile));importLabel(profile);}return;}
 if(id==43){chooseEntry(1);return;}
 if(id==55||id==56){snapshot(id==56);return;}
 if(id==42||id==46){
 GetWindowTextW(ui[41],label,120);
 if(!*ws(label)){tip(TR(L"Informe nome e reino.",L"Enter name and realm.",L"Indica nombre y reino."));return;}
 if(id==42&&who){
 GetWindowTextW(prof,profile,cap(profile));W last[120],current[120];identity(hero.info,last);identity(profile,current);
 if(*current&&!eq(last,current))COPY(hero.info,profile);else hero.info[0]=0;
 who=0;hero.memo[0]=0;hero.noMemo=0;}
 else{GetWindowTextW(prof,profile,cap(profile));if(who&&wrongProfile())return;
 GetWindowTextW(ui[45],hero.memo,1200);COPY(hero.info,profile);}
 COPY(hero.name,label);int fresh=!who;if(!saveHero()){issue();return;}
 if(fresh){SetWindowTextW(prof,hero.info);thread=count=activeRow=0;clear(history[0],8*8200);previousGoal[0]=0;intro();openPage(0);showMood(1);}else{openPage(0);updateName();}return;}
 if(!who){tip(TR(L"Primeiro crie um perfil com nome e reino.",L"Create a profile with name and realm first.",L"Primero crea un perfil con nombre y reino."));return;}
 if((id==50||id==51||id==52)&&!thread){tip(TR(L"Abra uma conversa em Conversas primeiro.",L"Open a conversation in Chats first.",L"Abre una conversación primero."));return;}
 if(id==68){summarize();return;}
 if(id==39){hero.noMemo=!hero.noMemo;collectGoal();panelText();updateName();if(!saveHero())issue();return;}
 if(id==49){chooseEntry(0);return;}
 if(id==50&&thread){GetWindowTextW(ui[48],title.title,96);if(*ws(title.title)&&!writeData(thread,2,who,0,&title,sizeof title))issue();else SetWindowTextW(ui[48],L"");return;}
 if(id==51){exportDiary();return;}
 if((id==53||(id==52&&thread))&&confirm(id==53?
 TR(L"Apagar este perfil, todas as suas conversas e a cópia de segurança da conta? Não é possível desfazer.",L"Delete this profile, all its chats and the account backup? This cannot be undone.",L"¿Borrar este perfil, todos sus chats y la copia de la cuenta? Es irreversible."):
 TR(L"Apagar a conversa aberta e a cópia de segurança da conta? Não é possível desfazer.",L"Delete the open chat and the account backup? This cannot be undone.",L"¿Borrar el chat abierto y la copia de la cuenta? Es irreversible."))){
 if(!DeleteFileW(backupFile)&&GetLastError()!=2){issue();return;}
 if(!deleteDiary(id==53)){issue();return;}
 if(id==53){who=0;clear((W*)&hero,sizeof hero/2);SetWindowTextW(prof,L"");}
 resetChat();collectGoal();openPage(1);updateName();}
}
