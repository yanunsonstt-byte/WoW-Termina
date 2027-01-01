// Native, per-user setup front end. Only NSIS modifies the installation.
#include <stddef.h>
typedef void *H;
typedef long long N;
typedef unsigned int U;
typedef unsigned char B;
typedef wchar_t W;
typedef struct{int l,t,r,b;} Rect;
typedef struct{U type,id,item,action,state;H handle,dc;Rect rc;N data;} Draw;
extern H CreateSolidBrush(U),CreateIconFromResourceEx(B*,U,int,U,int,int,U),CreateMutexW(H,int,W*),SelectObject(H,H);
extern int GetClientRect(H,Rect*),GetWindowRect(H,Rect*),GetSystemMetrics(int),InvalidateRect(H,H,int),DeleteObject(H),SetBkMode(H,int),SetStretchBltMode(H,int),StretchDIBits(H,int,int,int,int,int,int,int,int,H,H,U,U),IsDialogMessageW(H,H);
extern H BeginPaint(H,H),GetModuleHandleW(H),LoadCursorW(H,W*),SetFocus(H),GetFocus(void),CreateWindowExW(U,W*,W*,U,int,int,int,int,H,H,H,H);
extern int EndPaint(H,H),FillRect(H,Rect*,H),DrawTextW(H,const W*,int,Rect*,U),RegisterClassW(H),EnableWindow(H,int),ShowWindow(H,int),SetWindowTextW(H,const W*);
extern U SetTextColor(H,U),SetBkColor(H,U),GetLastError(void),GetEnvironmentVariableW(W*,W*,U),GetFileAttributesW(W*),WaitForSingleObject(H,U);
extern H CreateFontW(int,int,int,int,int,U,U,U,U,U,U,U,U,W*),CreateCompatibleDC(H),CreateCompatibleBitmap(H,int,int),WindowFromPoint(N);
extern int GetCursorPos(H),DeleteDC(H),BitBlt(H,int,int,int,int,H,int,int,U),SystemParametersInfoW(U,U,H,U);
extern int GetMessageW(H,H,U,U),TranslateMessage(H),DispatchMessageW(H),MessageBoxW(H,W*,W*,U);
extern N SendMessageW(H,U,N,N),DefWindowProcW(H,U,N,N),SetTimer(H,N,U,H);
extern void PostQuitMessage(int),ExitProcess(U),CoTaskMemFree(H),CoUninitialize(void);
extern H SHBrowseForFolderW(H),ShellExecuteW(H,W*,W*,W*,W*,int);
extern int SHGetPathFromIDListW(H,W*),CoInitializeEx(H,U),SetEnvironmentVariableW(W*,W*),SetDefaultDllDirectories(U);
extern int CreateProcessW(W*,W*,H,H,int,U,H,W*,H,H),GetExitCodeProcess(H,U*),CloseHandle(H),RegSetKeyValueW(H,W*,W*,U,H,U);
extern B cover[],image[],iconData[],iconEnd[];
#define TR(p,e,s) (lang==1?L##e:lang==2?L##s:L##p)
#define C(r,g,b) ((r)|((g)<<8)|((b)<<16))
#define GOLD C(241,201,137)
#define PAPER C(255,242,215)
#define DIM C(182,183,202)
#define MINT C(132,226,200)
#define RED C(255,162,134)
#define INK C(19,19,33)
#define PANEL C(28,28,46)
#define EDGE C(67,65,84)
#define WW 900
#define HH 590
static H w,inst,btn[10],child,title,heading,plain,medium,small,bold,tag,hover;
static W package[1024],client[1024],installDir[1024],app[1100],command[1100],scratch[1100],locale[12];
static int lang,addon=1,valid,screen,phase,code,manual,warning,upgrading,inside;
static int length(W*s){int n=0;while(s[n])n++;return n;}
static void join(W*d,W*a,W*b){int n=0;while(*a)d[n++]=*a++;while(*b)d[n++]=*b++;d[n]=0;}
static int exists(W*base,W*name,int folder){
 if(!*base||length(base)>950)return 0;
 join(scratch,base,name);U flags=GetFileAttributesW(scratch);
 return flags!=~0u&&!!(flags&16)==folder;
}
static int checkGame(W*base){
 return *base&&length(base)<208&&
 (exists(base,L"\\Wow.exe",0)||exists(base,L"\\WoWForever.exe",0)||exists(base,L"\\Wow-64.exe",0))&&
 (exists(base,L"\\Data",1)||exists(base,L"\\Interface\\AddOns",1));
}
static H font(W*name,int h,int weight){return CreateFontW(-h,0,0,0,weight,0,0,0,1,0,0,5,0,name);}
static void box(H dc,int x,int y,int width,int height,U color){
 Rect r={x,y,x+width,y+height};H brush=CreateSolidBrush(color);FillRect(dc,&r,brush);DeleteObject(brush);
}
static void diamond(H dc,int x,int y,int r,U color){
 for(int i=-r;i<=r;i++){int a=i<0?r+i:r-i;box(dc,x-a,y+i,2*a+1,1,color);}
}
static void label(H dc,int x,int y,int width,int height,H f,W*s,U col,U flags){
 Rect r={x,y,x+width,y+height};H old=SelectObject(dc,f);
 SetBkMode(dc,1);SetTextColor(dc,col);
 DrawTextW(dc,s,-1,&r,0x824|(flags==4?0x4000:0x8000|flags));SelectObject(dc,old);
}
static W*langName(){return TR("Português","English","Español");}
static W*mainText(){
 if(screen==2)return TR("Abrir Termina","Launch Termina","Abrir Termina");
 if(screen==3)return TR("Revisar instalação","Review setup","Revisar instalación");
 if(screen==1)return TR("Instalando…","Installing…","Instalando…");
 if(addon&&!valid)return TR("Localizar jogo","Find game","Buscar juego");
 return upgrading?TR("Atualizar Termina","Update Termina","Actualizar Termina"):TR("Instalar Termina","Install Termina","Instalar Termina");
}
static W*step(int i){
 return i==0?TR("Configuração","Setup","Configuración"):i==1?TR("Instalação","Installation","Instalación"):TR("Conclusão","Finish","Finalización");
}
static W*progress(){
 if(phase==0)return TR("Preparando arquivos…","Preparing files…","Preparando archivos…");
 if(phase==1)return TR("Aguardando o Termina fechar…","Waiting for Termina to close…","Esperando a que se cierre Termina…");
 if(phase==2)return TR("Extraindo o aplicativo…","Extracting application…","Extrayendo la aplicación…");
 if(phase==3)return TR("Criando atalhos…","Creating shortcuts…","Creando accesos directos…");
 if(phase==4&&addon)return TR("Instalando o addon…","Installing addon…","Instalando el addon…");
 return TR("Finalizando…","Finishing…","Finalizando…");
}
static W*status(){
 if(!addon)return TR("Somente o aplicativo. O addon ficará na pasta do Termina.","App only. The addon stays in the Termina folder.","Solo la aplicación. El addon quedará en la carpeta de Termina.");
 if(warning)return TR("Pasta inválida. Selecione a pasta do jogo que contém o executável.","Invalid folder. Select the game folder containing its executable.","Carpeta no válida. Elige la carpeta que contiene el ejecutable.");
 if(!valid)return TR("Selecione a pasta que contém Wow.exe ou WoWForever.exe.","Choose the folder containing Wow.exe or WoWForever.exe.","Elige la carpeta con Wow.exe o WoWForever.exe.");
 return manual?TR("Pasta válida. O addon vai para Interface\\AddOns\\WoWTermina.","Valid folder. Addon goes to Interface\\AddOns\\WoWTermina.","Carpeta válida. El addon va a Interface\\AddOns\\WoWTermina."):
 TR("Jogo encontrado. Confira se esta é a pasta do Forever.","Game found. Check that this is your Forever folder.","Juego detectado. Comprueba que sea la carpeta de Forever.");
}
static void drawForm(H dc){
 label(dc,267,253,596,41,heading,TR("Onde instalar","Install locations","Dónde instalar"),PAPER,0);
 label(dc,267,301,595,24,bold,TR("Aplicativo e atalhos","Application and shortcuts","Aplicación y accesos directos"),GOLD,0);
 label(dc,267,325,591,25,plain,installDir,DIM,4);
 box(dc,267,361,594,1,EDGE);
 box(dc,267,414,466,40,addon?EDGE:PANEL);box(dc,268,415,464,38,INK);
 label(dc,280,414,440,40,plain,!addon?TR("Desativado","Disabled","Desactivado"):valid?client:TR("Selecione a pasta do jogo","Choose your game folder","Elige la carpeta del juego"),addon&&valid?PAPER:DIM,4);
 U col=!addon?DIM:valid?MINT:warning?RED:GOLD;
 diamond(dc,273,476,4,col);label(dc,286,461,580,29,small,status(),col,0);
}
static void drawResult(H dc){
 W*head=screen==1?TR("Instalando o Termina","Installing Termina","Instalando Termina"):
 screen==3?TR("Instalação interrompida","Setup interrupted","Instalación interrumpida"):
 code==4?TR("Addon pendente","Addon pending","Addon pendiente"):
 TR("Tudo pronto!","You're ready!","¡Todo listo!");
 label(dc,267,268,590,50,heading,head,PAPER,0);
 if(screen==1){
 label(dc,267,328,590,33,medium,progress(),GOLD,0);
 box(dc,268,379,590,8,EDGE);int n=phase*102+36;box(dc,268,379,n,8,GOLD);diamond(dc,268+n,383,7,PAPER);
 label(dc,267,408,595,31,plain,TR("Mantenha esta janela aberta até o fim da instalação.","Keep this window open until setup finishes.","Deja esta ventana abierta hasta que termine la instalación."),DIM,0);
 }else if(screen==3){
 label(dc,267,334,594,34,medium,code==2?TR("Feche o WoW Termina e tente de novo.","Close WoW Termina and try again.","Cierra WoW Termina e inténtalo de nuevo."):code==6?TR("A pasta do jogo mudou. Escolha o cliente novamente.","Game folder changed. Select the game again.","La carpeta cambió. Elige el juego de nuevo."):TR("Confira o espaço em disco e a permissão de escrita.","Check disk space and write permissions.","Comprueba el espacio y los permisos de escritura."),RED,0);
 label(dc,267,382,585,40,plain,installDir,DIM,4);
 }else{
 label(dc,267,324,595,36,medium,TR("Termina instalado. Atalhos criados.","Termina installed. Shortcuts created.","Termina instalado. Accesos directos creados."),MINT,0);
 label(dc,267,369,594,30,plain,code==4?TR("O addon não foi copiado. Feche o jogo e confira as permissões.","Addon copy failed. Close the game and check permissions.","No se copió el addon. Cierra el juego y revisa los permisos."):addon?TR("Addon instalado. Entre no jogo e digite /termina no chat.","Addon installed. Enter the game and type /termina in chat.","Addon instalado. Entra al juego y escribe /termina en el chat."):status(),code==4?RED:DIM,0);
 if(code!=4)label(dc,267,415,590,30,small,addon?client:installDir,DIM,4);
 }
}
static void render(H dc){
 box(dc,0,0,WW,HH,INK);
 int info[12]={40,1920,-640,0x180001};SetStretchBltMode(dc,4);
 StretchDIBits(dc,0,-24,WW,286,0,0,1920,640,cover,info,0,0x00cc0020);
 box(dc,0,234,WW,HH-234,INK);
 box(dc,0,232,WW,2,C(176,133,80));
 diamond(dc,450,233,9,INK);diamond(dc,450,233,6,GOLD);diamond(dc,450,233,3,INK);
 box(dc,46,54,28,1,GOLD);diamond(dc,79,54,3,GOLD);
 label(dc,92,40,350,29,tag,L"W O W   F O R E V E R    /    B E T A   " VERSION,GOLD,0);
 label(dc,44,68,580,91,title,L"WoW Termina",INK,0);
 label(dc,42,65,580,91,title,L"WoW Termina",PAPER,0);
 label(dc,47,156,490,32,medium,TR("Seu guia de aventuras em Azeroth","Your guide to adventures in Azeroth","Tu guía de aventuras en Azeroth"),PAPER,0);
 box(dc,229,265,1,215,EDGE);
 label(dc,36,259,184,30,tag,TR("E T A P A S","S T E P S","P A S O S"),GOLD,0);
 int now=screen==3?1:screen;
 for(int i=0;i<3;i++){
 int y=328+i*57;U col=i==now?GOLD:i<now?MINT:EDGE;
 if(i<2)box(dc,52,y+16,1,26,i<now?MINT:EDGE);
 diamond(dc,52,y,15,col);diamond(dc,52,y,13,i==now?GOLD:INK);
 label(dc,40,y-12,25,24,bold,i==0?L"1":i==1?L"2":L"3",i==now?INK:i<now?MINT:DIM,1);
 label(dc,83,y-18,141,36,i==now?bold:plain,step(i),i==now?PAPER:i<now?MINT:DIM,0);
 }
 box(dc,0,508,WW,82,PANEL);box(dc,0,508,WW,1,EDGE);
 label(dc,36,530,404,38,small,screen==0?TR("Feche o jogo e o Termina antes de instalar.","Close the game and Termina before installing.","Cierra el juego y Termina antes de instalar."):L"WoW Termina     /     " VERSION L"   Beta",DIM,0);
}
static void draw(Draw*d){
 H dc=d->dc;int i=d->id,a=d->rc.r,b=d->rc.b;
 int hot=(hover==d->handle),focus=d->state&16,down=d->state&1,off=d->state&4;
 W*txt=i==1?mainText():i==2?(screen==2?TR("Concluir","Finish","Finalizar"):TR("Cancelar","Cancel","Cancelar")):
 i==3?langName():i==4?L"×":i==5?L"−":i==6?TR("Procurar","Browse","Examinar"):i==7?TR("Instalar addon do WoW Forever","Install WoW Forever addon","Instalar addon de WoW Forever"):TR("Revisar pasta","Review folder","Revisar carpeta");
 if(i==7){
 box(dc,0,0,a,b,INK);
 label(dc,0,0,a-86,b,bold,txt,hot||focus?PAPER:GOLD,0);
 label(dc,a-146,0,87,b,small,addon?TR("Ativado","On","Activado"):TR("Desativado","Off","Desactivado"),addon?MINT:DIM,2);
 box(dc,a-46,8,44,22,focus?PAPER:addon?MINT:EDGE);
 box(dc,a-44,10,40,18,addon?C(37,76,77):PANEL);box(dc,a-(addon?21:42),12,15,14,addon?MINT:DIM);
 return;
 }
 U outer=focus?PAPER:hot?GOLD:i==1?GOLD:EDGE;
 U bg=i==1?(off?EDGE:down?C(191,143,89):hot?PAPER:GOLD):down?EDGE:hot?C(57,51,66):i<=5?INK:PANEL;
 box(dc,0,0,a,b,outer);box(dc,1,1,a-2,b-2,bg);
 if(i==1){
 box(dc,3,3,a-6,b-6,C(176,130,79));box(dc,4,4,a-8,b-8,bg);
 diamond(dc,18,b/2,4,INK);diamond(dc,a-19,b/2,4,INK);
 }
 label(dc,0,0,a,b,i==1?medium:i==4||i==5?heading:i==3?small:bold,txt,off?DIM:i==1?INK:hot?GOLD:PAPER,1);
}
static void refresh(){
 SetWindowTextW(btn[1],mainText());SetWindowTextW(btn[3],langName());
 SetWindowTextW(btn[2],screen==2?TR("Concluir","Finish","Finalizar"):TR("Cancelar","Cancel","Cancelar"));
 SetWindowTextW(btn[6],TR("Procurar pasta","Browse for folder","Buscar carpeta"));
 SetWindowTextW(btn[7],addon?TR("Addon ativado","Addon on","Addon activado"):TR("Addon desativado","Addon off","Addon desactivado"));
 SetWindowTextW(btn[4],TR("Fechar","Close","Cerrar"));SetWindowTextW(btn[5],TR("Minimizar","Minimize","Minimizar"));
 SetWindowTextW(btn[8],TR("Revisar pasta","Review folder","Revisar carpeta"));
 for(int i=1;i<=8;i++){
 int show=i<=5?1:i==8?screen==2&&code==4:!screen;
 EnableWindow(btn[i],(screen!=1||i==5)&&(i!=6||addon));
 ShowWindow(btn[i],show?5:0);InvalidateRect(btn[i],0,0);}
 InvalidateRect(w,0,0);
}
static void pick(){
 static W name[300],path[300];
 struct{H owner,installDir;W*name,*title;U flags;H fn;N arg;int image;} b={w,0,name,TR("Selecione a pasta do jogo que contém Wow.exe ou WoWForever.exe","Choose the game folder containing Wow.exe or WoWForever.exe","Elige la carpeta del juego que contiene Wow.exe o WoWForever.exe"),0x51,0,0,0};
 inside=1;H p=SHBrowseForFolderW(&b);inside=0;if(!p)return;
 int ok=SHGetPathFromIDListW(p,path);CoTaskMemFree(p);
 valid=ok&&checkGame(path);warning=!valid;manual=1;
 join(client,valid?path:L"",L"");refresh();
}
static void finish(int result){
 code=result;screen=code==0||code==4?2:3;
 if(screen==2){
 W*lc=TR("pt","en","es");
 RegSetKeyValueW((H)(N)-2147483647,L"Software\\WoWTermina",L"Language",1,lc,6);
 }
 refresh();SetFocus(btn[1]);
}
static void install(){
 if(addon&&(!valid||!checkGame(client))){valid=0;refresh();pick();return;}
 if(!SetEnvironmentVariableW(L"TERMINA_ADDON",addon?L"1":L"0")||
 !SetEnvironmentVariableW(L"TERMINA_CLIENT",addon?client:L"")){finish(3);return;}
 struct{U cb;W*r,*desk,*title;U fields[8];unsigned short show,reserved;H data,in,out,err;} si={0};
 struct{H process,thread;U pid,tid;} pi={0};
 si.cb=sizeof si;
 join(command,L"\"",package);join(command+length(command),L"\" /S /TERMUI",L"");
 if(!CreateProcessW(package,command,0,0,0,0,0,0,&si,&pi)){finish(3);return;}
 child=pi.process;CloseHandle(pi.thread);screen=1;phase=0;refresh();
}
static void action(int i){
 if(inside)return;
 if(i==5){ShowWindow(w,6);return;}
 if(screen==1)return;
 if(i==2||i==4){PostQuitMessage(screen?code:1);return;}
 if(i==3){lang=(lang+1)%3;refresh();return;}
 if(i==8&&screen==2&&code==4){screen=0;refresh();return;}
 if(i==1&&screen==2){
 if((N)ShellExecuteW(w,L"open",app,0,installDir,1)>32)PostQuitMessage(code);
 else MessageBoxW(w,TR("Use o atalho do Termina para abrir.","Use the Termina shortcut to launch.","Usa el acceso directo para abrir Termina."),L"WoW Termina",48);
 return;}
 if(i==1&&screen==3){screen=0;valid=checkGame(client);refresh();return;}
 if(screen)return;
 if(i==7){addon=!addon;refresh();}
 if(i==6&&addon)pick();
 if(i==1)install();
}
static void tick(){
 if(child&&WaitForSingleObject(child,0)==0){
 U rc=3;GetExitCodeProcess(child,&rc);CloseHandle(child);child=0;
 finish(rc);return;}
 N pos=0;if(!GetCursorPos(&pos))return;
 H now=WindowFromPoint(pos);if(now==hover)return;
 H prev=hover;hover=now;
 for(int i=1;i<=8;i++)if(prev==btn[i]||now==btn[i])InvalidateRect(btn[i],0,0);
}
static N proc(H hwnd,U msg,N a,N b){
 if(msg==20)return 1;
 if(msg==15||msg==792){
 N ps[16];H target=msg==15?BeginPaint(hwnd,ps):(H)a;
 H dc=CreateCompatibleDC(target),bitmap=CreateCompatibleBitmap(target,WW,HH),old=SelectObject(dc,bitmap);
 render(dc);if(screen)drawResult(dc);else drawForm(dc);
 BitBlt(target,0,0,WW,HH,dc,0,0,0x00cc0020);
 SelectObject(dc,old);DeleteObject(bitmap);DeleteDC(dc);
 if(msg==15)EndPaint(hwnd,ps);
 return 0;}
 if(msg==43){draw((Draw*)b);return 1;}
 if(msg==275){tick();return 0;}
 if(msg==0x8077&&screen==1&&a>=1&&a<=5){phase=a;InvalidateRect(hwnd,0,0);return 0;}
 if(msg==273&&!(a>>16)){action(a);return 0;}
 if(msg==16){action(4);return 0;}
 if(msg==132){Rect r;GetWindowRect(hwnd,&r);int y=(short)(b>>16)-r.t;
 if(y>=0&&y<232&&(y>55||(short)b-r.l<675))return 2;}
 if(msg==163)return 0;
 return DefWindowProcW(hwnd,msg,a,b);
}
static void button(int id,int x,int y,int width,int height){
 btn[id]=CreateWindowExW(0,L"BUTTON",L"",0x4001000b,x,y,width,height,w,(H)(N)id,inst,0);
 if(!btn[id])ExitProcess(3);
}
static void shade(){
 // Darken the left edge for text contrast while preserving the clock and moon.
 extern B cover[];
 for(int y=0;y<640;y++)for(int x=0;x<1920;x++){
 int opacity=x<1100?(1100-x)*184/1100:0;
 if(y>488)opacity+=(y-488)*(255-opacity)/152;
 int p=3*(1920*y+x);
 for(int k=0;k<3;k++)cover[p+k]=(image[p+k]*(255-opacity)+(k?16:34)*opacity)/255;
 }
}
B cover[1920*640*3];
static void env(W*key,W*dst,U size){U n=GetEnvironmentVariableW(key,dst,size);if(!n||n>=size)dst[0]=0;}
void start(void){
 SetDefaultDllDirectories(0x800);
 H lock=CreateMutexW(0,0,L"Local\\WoWTerminaInstaller");
 if(!lock||GetLastError()==183){MessageBoxW(0,L"WoW Termina Setup · A instalação já está aberta. / Setup is already running.",L"WoW Termina",64);ExitProcess(1);}
 env(L"TERMINA_PACKAGE",package,1024);env(L"TERMINA_CLIENT",client,1024);env(L"TERMINA_ROOT",installDir,1024);env(L"TERMINA_LANG",locale,12);
 if(!*installDir||!*package||length(installDir)>210)ExitProcess(3);
 lang=locale[0]=='e'?locale[1]=='s'?2:1:0;
 join(app,installDir,L"\\app\\WoW-Termina.exe");
 upgrading=exists(installDir,L"\\app\\WoW-Termina.exe",0);valid=checkGame(client);
 CoInitializeEx(0,2);inst=GetModuleHandleW(0);shade();
 title=font(L"Palatino Linotype",73,700);heading=font(L"Palatino Linotype",32,700);
 plain=font(L"Segoe UI",16,400);medium=font(L"Segoe UI",19,600);small=font(L"Segoe UI",15,400);
 bold=font(L"Segoe UI",17,600);tag=font(L"Segoe UI",13,700);
 struct{U style;N(*fn)(H,U,N,N);int a,b;H module,icon,cursor,brush;W*menu,*name;} wc={0};
 wc.style=0x20000;wc.fn=proc;wc.module=inst;wc.name=L"WoWTerminaWizard112";
 wc.icon=CreateIconFromResourceEx(iconData,iconEnd-iconData,1,0x30000,32,32,0);wc.cursor=LoadCursorW(0,(W*)32512);
 if(!RegisterClassW(&wc))ExitProcess(3);
 Rect r={0,0,GetSystemMetrics(0),GetSystemMetrics(1)};SystemParametersInfoW(48,0,&r,0);
 int x=(r.l+r.r-WW)/2,y=(r.t+r.b-HH)/2;
 w=CreateWindowExW(0x40000,wc.name,L"WoW Termina Setup " VERSION,0x82020000,x<r.l?r.l:x,y<r.t?r.t:y,WW,HH,0,0,inst,0);
 if(!w)ExitProcess(3);
 button(3,679,17,112,34);button(5,799,17,36,34);button(4,842,17,36,34);
 button(7,267,370,594,38);button(6,745,414,116,40);button(8,267,416,180,40);
 button(2,503,526,118,46);button(1,633,525,228,48);
 refresh();ShowWindow(w,5);SetFocus(btn[1]);
 if(!SetTimer(w,1,65,0))ExitProcess(3);
 struct{H hwnd;U msg;N wp,lp;U time;int x,y;U priv;}m;
 while(GetMessageW(&m,0,0,0)>0){
 if(m.msg==256&&m.wp==27){action(4);continue;}
 if(m.msg==256&&m.wp==13){H focus=GetFocus();for(int i=1;i<=8;i++)if(focus==btn[i])action(i);continue;}
 if(m.msg==256&&m.wp==9&&IsDialogMessageW(w,&m))continue;
 TranslateMessage(&m);DispatchMessageW(&m);}
 CoUninitialize();ExitProcess(m.wp);
}
