extern H GetFocus(void);

typedef struct{int l,t,r,b;} Rect;
typedef struct{U type,id,item,action,state;H handle,dc;Rect rc;N data;} Draw;
typedef struct{U size;H owner,instance;W*filter,*custom;U maxCustom,index;W*file;U max;W*name;U nameMax;W*dir,*title;U flags;unsigned short offset,ext;W*def;N data;H hook;W*tmpl;H reserved;U reserved2,flags2;} Dialog;
extern H CreateSolidBrush(U),CreateIconFromResourceEx(B*,U,int,U,int,int,U),LoadLibraryExW(W*,H,U),CreateFileW(W*,U,U,H,U,U,H),CreateMutexW(H,int,W*),SelectObject(H,H);
extern int GetClientRect(H,Rect*),GetWindowRect(H,Rect*),GetSystemMetrics(int),GetOpenFileNameW(Dialog*),ReadFile(H,H,U,U*,H),GetDlgCtrlID(H),GetFileSize(H,U*),RegisterHotKey(H,int,U,U),UnregisterHotKey(H,int),IsWindowVisible(H),IsIconic(H),SetForegroundWindow(H),MoveWindow(H,int,int,int,int,int),InvalidateRect(H,H,int),DeleteObject(H),SetBkMode(H,int),SetStretchBltMode(H,int),StretchDIBits(H,int,int,int,int,int,int,int,int,H,H,U,U),IsDialogMessageW(H,H);
#include "update.h"
extern short GetKeyState(int);
extern H BeginPaint(H,H);
extern int EndPaint(H,H),FillRect(H,Rect*,H),DrawTextW(H,const W*,int,Rect*,U);
extern U SetTextColor(H,U),SetBkColor(H,U);
#define RGB(r,g,b) ((r)|((g)<<8)|((b)<<16))
#define BG RGB(14,15,25)
#define PANEL RGB(29,29,44)
#define DARK RGB(21,22,34)
#define EDIT RGB(35,36,51)
#define GOLD RGB(229,196,142)
#define INK RGB(244,240,233)
#define DIM RGB(192,185,205)
#define MINT RGB(149,204,189)
#define LINE RGB(73,69,79)
static H ui[90],back,editBrush,chatBrush,serif,small,strong,logo,heroFont,richFont;
static int cw,ch,topY,side,x0,x1,mid,span,pinned,hot,ready,rich,showSources;
static W storedModel[180],fileName[1000],tmpTitle[180];
static H make(W*type,W*text,int id,U style,H f){
 H h=CreateWindowExW(0,type,text,0x50000000|style,1,1,1,1,window,(H)(N)id,inst,0);
 ui[id]=h;SendMessageW(h,48,(N)f,0);return h;
}
static H button(int id,W*t){return make(L"BUTTON",t,id,0x1000b,strong);}
static H field(int id,int limit,int multiline){
 H h=make(L"EDIT",L"",id,0x10000|(multiline?0x1044:128),font);
 SendMessageW(h,197,limit,0);SendMessageW(h,211,3,0x80008);return h;
}
static H face(W*name,int height,int weight){return CreateFontW(-height,0,0,0,weight,0,0,0,1,0,0,5,0,name);}
static void box(H dc,int x,int y,int w,int h,U color){
 Rect r={x,y,x+w,y+h};H b=CreateSolidBrush(color);FillRect(dc,&r,b);DeleteObject(b);
}
static void text(H dc,int x,int y,int w,int h,H f,const W*t,U color,int center){
 H old=SelectObject(dc,f);SetBkMode(dc,1);SetTextColor(dc,color);Rect r={x,y,x+w,y+h};
 DrawTextW(dc,t,-1,&r,0x824|0x8000|center);SelectObject(dc,old);
}
static void trim(H dc,int x,int y,int w,int h,U border,U fill){
 box(dc,x,y,w,h,border);box(dc,x+1,y+1,w-2,h-2,fill);
}
static void place(int i,int x,int y,int w,int h){MoveWindow(ui[i],x,y,w,h,1);}
#include "journal.h"
#include "help.h"
#include "companions.h"
static void layout(){
 if(!ready)return;Rect r;GetClientRect(window,&r);if(r.r<500||r.b<450)return;
 cw=r.r;ch=r.b;topY=ch-551;if(topY>224)topY=224;if(topY<58)topY=58;
 x0=cw>1530?(cw-1490)/2:18;x1=cw-x0;
 side=cw>1180?320:278;mid=x0+side+16;span=x1-mid;
 int l=x0+14,w=side-28,t=topY+12;
 place(4,l,t+34,w-76,32);place(7,l+w-70,t+34,70,32);
 place(8,l,t+73,100,27);place(19,l+106,t+73,w-106,27);
 place(20,l,t+108,w,260);place(77,l,t+108,w,29);
 place(21,l+1,t+176,w-2,57);
 place(6,l,t+243,w/2-3,30);place(12,l+w/2+3,t+243,w/2-3,30);
 place(13,l,t+279,w/2-3,30);place(14,l+w/2+3,t+279,w/2-3,30);
 int cy=ch-198;
 for(int i=0;i<4;i++)place(30+i,l+1+(i%2)*(w/2+5),cy+54+(i/2)*49,w/2-12,24);
 place(5,l,cy+136,w,28);place(34,l,cy+167,w,22);
 place(2,x1-163,t+7,145,31);place(3,x1-311,t+7,136,31);
 place(22,mid+23,t+84,span-42,ch-t-283);
 place(23,mid+20,ch-150,span-40,57);
 place(10,mid+18,ch-81,110,34);place(11,mid+135,ch-81,132,34);
 place(69,cw-378,14,120,34);
 place(15,cw-248,14,230,34);place(1,x1-137,ch-81,119,34);
 place(24,mid+16,ch-36,span-32,24);
 panelLayout();
 InvalidateRect(window,0,0);
}
static void paint(){
 N ps[16];H dc=BeginPaint(window,ps);
 box(dc,0,0,cw,ch,BG);
 int h=topY,info[12]={40,1920,-640,0x180001,0,0,0,0,0,0};
 int srcH=cw?1920*h/cw:300;if(srcH>640)srcH=640;
 SetStretchBltMode(dc,4);StretchDIBits(dc,0,0,cw,h,0,(640-srcH)/2,1920,srcH,image,info,0,0x00cc0020);
 box(dc,0,h-2,cw,2,GOLD);
 int xx=x0+24;
 H title=h<105?heroFont:logo;
 int ty=h/2-(h>=110?46:36);
 text(dc,xx+1,ty+2,520,72,title,L"WoW Termina",BG,0);
 text(dc,xx,ty,520,72,title,L"WoW Termina",RGB(255,233,188),0);
 if(h>=110){
  box(dc,xx+3,h/2+34,31,1,GOLD);
  text(dc,xx+44,h/2+21,370,26,strong,TR(L"Guia de Azeroth",L"Guide to Azeroth",L"Guía de Azeroth"),INK,0);
 }
 int t=topY+12,l=x0+14,w=side-28;
 trim(dc,x0,t,side,ch-t-10,LINE,PANEL);
 trim(dc,mid,t,span,ch-t-10,LINE,DARK);
 text(dc,l,t+2,w-94,30,serif,connected?TR(L"Plano ChatGPT",L"ChatGPT plan",L"Plan ChatGPT"):TR(L"Minha conta",L"My account",L"Mi cuenta"),GOLD,0);
 text(dc,l,t+2,w-2,30,small,busy&&loginMode?TR(L"Aguarde…",L"Please wait…",L"Espera…"):connected?TR(L"Conectado",L"Connected",L"Conectado"):TR(L"Sem sessão",L"Signed out",L"Sin sesión"),connected?MINT:DIM,2);
 text(dc,l,t+141,w-103,34,serif,who&&!temporary?hero.name:TR(L"Personagem",L"Character",L"Personaje"),GOLD,0);
 text(dc,l,t+142,w-2,32,small,TR(L"Cole /termina",L"Paste /termina",L"Pega /termina"),MINT,2);
 trim(dc,l,t+175,w,59,LINE,EDIT);
 int cy=ch-198;
 text(dc,l,cy+1,w,30,serif,TR(L"Lucro do farm",L"Farming profit",L"Ganancias"),GOLD,0);
 if(hot)text(dc,l,cy+1,w-1,30,small,L"Ctrl + Alt + T",DIM,2);
 for(int i=0;i<4;i++){
 int x=l+(i%2)*(w/2+5),y=cy+(i/2)*49;
 text(dc,x,y+31,w/2-5,21,small,i==0?TR(L"Venda (g)",L"Sales (g)",L"Venta (g)"):i==1?TR(L"Custos (g)",L"Costs (g)",L"Costes (g)"):i==2?TR(L"Taxa (%)",L"Fee (%)",L"Tasa (%)"):TR(L"Minutos",L"Minutes",L"Minutos"),DIM,0);
 trim(dc,x,y+53,w/2-10,26,LINE,EDIT);}
 if(cy>t+335)box(dc,l,cy-9,w,1,LINE);
 trim(dc,mid+13,ch-160,span-26,122,LINE,EDIT);
 EndPaint(window,ps);
}
static void drawButton(Draw*d){
 if(d->id==35){paintGuide(d);return;} if(d->id>=58&&d->id<=61){card(d);return;}
 W title[100];GetWindowTextW(d->handle,title,100);
 int id=d->id,w=d->rc.r,h=d->rc.b;
 int gold=id==87||id==66||id==1||id==4&&!connected,active=(id==79+lesson&&page==3)||(id==78&&page==3)||(id==38&&temporary)||(id==10&&withImage)||(id==19&&keep)||(id==3&&pinned);
 if(id==15){
  H dc=d->dc;
  trim(dc,0,0,w,h,d->state&16?INK:GOLD,d->state&1?EDIT:BG);
  U accent=d->state&4?DIM:GOLD;
  text(dc,11,0,32,h,strong,TR(L"PT",L"EN",L"ES"),accent,1);
  box(dc,49,8,1,h-16,LINE);
  text(dc,60,0,w-83,h,strong,title,d->state&4?DIM:INK,0);
  for(int i=0;i<5;i++)box(dc,w-20+i,h/2-2+i,9-2*i,1,accent);
  return;
 }
 U bg=gold?GOLD:active?RGB(35,83,82):RGB(43,43,60);
 U fg=gold?BG:active?MINT:INK;
 if(d->state&1){bg=RGB(73,62,73);fg=INK;}
 if(d->state&4){bg=PANEL;fg=DIM;}
 trim(d->dc,0,0,w,h,d->state&16?INK:gold?GOLD:active?MINT:RGB(81,77,91),bg);
 if(gold)box(d->dc,1,1,w-2,1,RGB(251,227,182));
 text(d->dc,3,0,w-6,h,id==4||id==19||id==8||id==15?small:strong,title,fg,1);
}
static int welcome,replaying;
static void put(const W*s,U color,int bold){
 struct {U size,mask,effects;int height,offset;U color;B charset,family;W face[32];} fmt;
 clear(fmt.face,32);
 fmt.size=sizeof fmt;fmt.mask=0xe0000001;fmt.effects=bold?1:0;
 fmt.height=bold==2?345:bold?222:color==MINT?230:265;fmt.color=color;
 fmt.offset=0;fmt.charset=1;fmt.family=0;
 add(fmt.face,bold==2?L"Palatino Linotype":L"Calibri");
 if(!page&&!replaying)SendMessageW(chat,207,0,0);SendMessageW(chat,177,-1,-1);
 if(rich)SendMessageW(chat,1092,1,(N)&fmt);
 SendMessageW(chat,194,0,(N)s);if(!replaying)SendMessageW(chat,183,0,0);if(!page&&!replaying)SendMessageW(chat,207,1,0);
}
static void tip(const W*s){SetWindowTextW(status,s);}
#include "clipboard.h"
static void intro(){
 welcome=1;SetWindowTextW(chat,L"");
 put(L"WOW FOREVER\r\n",GOLD,1);
 put(TR(L"Como posso ajudar na sua aventura?\r\n\r\n",L"How can I help on your adventure?\r\n\r\n",L"¿Cómo puedo ayudarte en tu aventura?\r\n\r\n"),INK,2);
 put(TR(L"Escreva sua dúvida ou anexe uma captura da missão. Para uma recomendação personalizada, cole o resumo de /termina em Personagem.\r\n\r\n",L"Ask a question or attach a screenshot. Paste your /termina summary into Character for tailored advice.\r\n\r\n",L"Pregunta o adjunta una captura. Pega el resumen de /termina en Personaje para recibir consejos personalizados.\r\n\r\n"),DIM,0);
 put(TR(L"ENTER - Enviar\r\nSHIFT + ENTER - Quebra de linha\r\nWIN + H - Ditado do Windows\r\nCTRL + V - Colar print\r\nCTRL + ALT + T - Mostrar ou ocultar",L"ENTER - Send\r\nSHIFT + ENTER - New line\r\nWIN + H - Windows voice typing\r\nCTRL + V - Paste screenshot\r\nCTRL + ALT + T - Show or hide",L"ENTER - Enviar\r\nSHIFT + ENTER - Salto de línea\r\nWIN + H - Dictado de Windows\r\nCTRL + V - Pegar captura\r\nCTRL + ALT + T - Mostrar u ocultar"),MINT,0);
 SendMessageW(chat,177,0,0);SendMessageW(chat,183,0,0);
}
static void attachmentOff(){
 clear(img64,len(img64));withImage=0;fileName[0]=0;SetWindowTextW(ui[10],TR(L"+  Imagem",L"+  Image",L"+  Imagen"));InvalidateRect(ui[10],0,1);
}
static void attach(){
 if(withImage){attachmentOff();tip(TR(L"Anexo removido.",L"Attachment removed.",L"Adjunto eliminado."));return;}
 Dialog d={0};d.size=sizeof d;d.owner=window;d.filter=TR(L"Captura de tela (PNG ou JPEG)\0*.png;*.jpg;*.jpeg\0",L"Screenshot (PNG or JPEG)\0*.png;*.jpg;*.jpeg\0",L"Captura (PNG o JPEG)\0*.png;*.jpg;*.jpeg\0");d.file=fileName;d.max=cap(fileName);d.title=TR(L"Enviar uma captura com a próxima pergunta",L"Send a screenshot with the next question",L"Enviar captura con la siguiente pregunta");d.flags=0x181c;
 fileName[0]=0;if(!GetOpenFileNameW(&d))return;
 H f=CreateFileW(fileName,0x80000000,1,0,3,128,0);
 if((N)f==-1){tip(TR(L"Não foi possível abrir a imagem.",L"Cannot open image.",L"No se pudo abrir la imagen."));return;}
 static B pic[3145728];U high=0,n=GetFileSize(f,&high),got=0;
 int ok=!high&&n>12&&n<=sizeof pic&&ReadFile(f,pic,n,&got,0)&&got==n;CloseHandle(f);
 if(!ok){for(U i=0;i<got;i++)((volatile B*)pic)[i]=0;tip(TR(L"Escolha uma imagem PNG ou JPG de até 3 MB.",L"Select a PNG or JPG up to 3 MB.",L"Selecciona un PNG o JPG de hasta 3 MB."));return;}
 jpeg=pic[0]==255&&pic[1]==216&&pic[2]==255;
 if(!jpeg&&!(pic[0]==137&&pic[1]==80&&pic[2]==78&&pic[3]==71)){for(U i=0;i<n;i++)((volatile B*)pic)[i]=0;tip(TR(L"Formato inválido. Use PNG ou JPG.",L"Invalid format. Use PNG or JPG.",L"Formato no válido. Usa PNG o JPG."));return;}
 U size=cap(img64);withImage=CryptBinaryToStringW(pic,n,0x40000001,img64,&size);
 for(U i=0;i<n;i++)((volatile B*)pic)[i]=0;
 if(!withImage){clear(img64,cap(img64));tip(TR(L"Erro ao preparar a imagem.",L"Cannot prepare image.",L"Error al preparar la imagen."));return;}
 W*name=fileName;for(W*p=name;*p;p++)if(*p=='\\')name=p+1;
 tmpTitle[0]=0;add(tmpTitle,TR(L"Ao enviar, a OpenAI receberá a imagem: ",L"OpenAI will receive this image when you send: ",L"Al enviar, OpenAI recibirá esta imagen: "));add(tmpTitle,name);tip(tmpTitle);
 SetWindowTextW(ui[10],TR(L"×  Remover",L"×  Remove",L"×  Quitar"));SetFocus(ask);
}
static void openLink(N b){
 struct{H from; N id; U code,msg;N wp,lp;int first,last;}*e=(void*)b;
 if(!e||e->from!=chat||e->code!=0x70b||e->msg!=514||e->first<0||e->last<=e->first||e->last-e->first>=1700)return;
 static W u[1800];struct {int first,last; W*buf;}range={e->first,e->last,u};
 u[0]=0;SendMessageW(chat,1099,0,(N)&range);
 if(!sourceKind(u))return;
 if(MessageBoxW(window,u,TR(L"Abrir este endereço no navegador?",L"Open this URL in your browser?",L"¿Abrir esta dirección en el navegador?"),0x124)==6)ShellExecuteW(window,L"open",u,0,0,1);
}
static void modelHint(){
 int available=connected&&models;
 SetWindowTextW(ui[77],connected?TR(L"Modelo de IA · atualize a lista",L"AI model · reload the list",L"Modelo de IA · actualiza la lista"):TR(L"Entre para escolher a IA",L"Sign in to choose an AI model",L"Entra para elegir la IA"));
 ShowWindow(search,available?5:0);ShowWindow(ui[77],available?0:5);
}
static void controls(int state){
 busy=state;
 for(int i=1;i<=21;i++)if(ui[i]&&i!=3&&i!=7)EnableWindow(ui[i],!state);
 for(int i=78;i<=89;i++)EnableWindow(ui[i],!state);
 for(int i=35;i<=68;i++)EnableWindow(ui[i],!state);
 EnableWindow(ask,!state);EnableWindow(search,!state&&connected&&models);
 InvalidateRect(window,0,0);
}
static void launch(int mode){
 loginMode=mode;controls(1);
 tip(mode==4?TR(L"Encerrando sessão…",L"Signing out…",L"Cerrando sesión…"):mode==1?TR(L"Autorize no navegador em até 5 minutos.",L"Approve in your browser within 5 minutes.",L"Autoriza en el navegador en 5 minutos."):mode?TR(L"Carregando modelos…",L"Loading models…",L"Cargando modelos…"):TR(L"Pesquisando fontes do Forever…",L"Searching Forever sources…",L"Buscando fuentes de Forever…"));
 H t=CreateThread(0,0,worker,0,0,0);
 if(t)CloseHandle(t);else{controls(0);tip(TR(L"Falha ao iniciar a consulta.",L"Cannot start request.",L"No se pudo iniciar la consulta."));}
}
extern H CreatePopupMenu(void);
extern int AppendMenuW(H,U,N,W*),TrackPopupMenu(H,U,int,int,int,H,H),DestroyMenu(H);
#include "stats.h"
#include "diary_ui.h"
static void submit(){
 if(busy)return;
 if(!connected){tip(TR(L"Entre com o ChatGPT antes de enviar.",L"Sign in with ChatGPT first.",L"Primero inicia sesión con ChatGPT."));SetFocus(pass);return;}
 if(!models){launch(2);return;}
 GetWindowTextW(prof,profile,cap(profile));GetWindowTextW(ask,question,cap(question));


 if(!*ws(question)&&withImage){question[0]=0;add(question,TR(L"Analise esta captura de WoW Forever e explique o próximo passo.",L"Review this WoW Forever screenshot and explain the next step.",L"Analiza esta captura de WoW Forever y explica el próximo paso."));}
 if(!*ws(question)){SetFocus(ask);return;}
 if(withImage){
 if(MessageBoxW(window,TR(L"Enviar a imagem selecionada para a OpenAI? Confira antes se ela contém dados pessoais.",L"Send this image to OpenAI? Check for personal information first.",L"¿Enviar la imagen a OpenAI? Comprueba antes si contiene datos personales."),TR(L"Confirmar anexo",L"Confirm attachment",L"Confirmar adjunto"),0x124)!=6)return;}
 choice=SendMessageW(search,327,0,0);if(choice<0||choice>=models)return;
 if(!temporary&&who&&wrongProfile())return;
 if(page)openPage(0);
 if(db&&!who&&!temporary){openPage(1);importLabel(profile);tip(TR(L"Crie um perfil ou use Temporário.",L"Create a profile or select Private.",L"Crea un perfil o usa Temporal."));return;}
 save(L"Model",slugs[choice]);recordStart();showMood(reaction(question)==2?2:3);
 if(welcome){SetWindowTextW(chat,L"");welcome=0;}
 caption(hero.guide,withImage);
 firstAt=0;sentAt=GetTickCount64();streamed=0;linkCount=0;launch(0);
}
static void endSession(){
 clear((W*)timings,sizeof timings/2);closeJournal();firstPick=0;openPage(0);updateName();
 clear(history[0],8*8200);count=0;SetWindowTextW(prof,L"");SetWindowTextW(ask,L"");attachmentOff();intro();
}
static void complete(){
 controls(0);modelHint();
 SetWindowTextW(pass,connected?TR(L"Sair",L"Sign out",L"Salir"):TR(L"Entrar com ChatGPT",L"Continue with ChatGPT",L"Entrar con ChatGPT"));
 SetWindowTextW(ui[8],connected?TR(L"Atualizar lista",L"Reload list",L"Actualizar lista"):TR(L"Outra conta",L"Switch user",L"Otra cuenta"));
 SetWindowTextW(submitButton,connected&&!models?TR(L"Recarregar",L"Reload",L"Recargar"):TR(L"Enviar",L"Send",L"Enviar"));
 if(!connected||!models)SendMessageW(search,331,0,0);
 if(loginMode==4){endSession();tip(revFail?TR(L"Sessão local encerrada. Confira a revogação em Limites.",L"Signed out locally. Check revocation in Usage.",L"Sesión local cerrada. Revisa la revocación en Límites."):TR(L"Sessão encerrada.",L"Signed out.",L"Sesión cerrada."));return;}
 if(!connected&&(httpCode==401||db))endSession();
 if(error){
 W report[360];report[0]=0;add(report,L"T");decimal(report,stage);
 if(httpCode&&httpCode!=200){add(report,L" / HTTP ");decimal(report,httpCode);}
 if(netCode){add(report,L" / Windows ");decimal(report,netCode);}
 add(report,L"  ");add(report,error);tip(report);put(L"\r\n",INK,0);put(report,RGB(255,160,131),1);put(L"\r\n\r\n",INK,0);
 if(loginMode&&connected&&!models)put(TR(L"Clique em Recarregar para tentar outra vez.\r\n",L"Click Reload to retry.\r\n",L"Pulsa Recargar para reintentar.\r\n"),DIM,0);
 }else if(loginMode){
 SendMessageW(search,331,0,0);int pick=0;storedModel[0]=0;load(L"Model",storedModel,sizeof storedModel);
 for(int i=0;i<models;i++){SendMessageW(search,323,0,(N)names[i]);if(eq(storedModel,slugs[i]))pick=i;}
 SendMessageW(search,334,pick,0);tip(TR(L"Plano ChatGPT ativo. Confira o modelo antes de enviar.",L"ChatGPT plan active. Check your model before sending.",L"Plan ChatGPT activo. Revisa el modelo antes de enviar."));
 }else{
 addTime();recordEnd();showMood(reaction(question));remember();if(!streamed)put(answer,INK,0);put(L"\r\n\r\n",INK,0);
 static W sources[27232];sourceList(sources,cap(sources));
 if(linkCount)put(TR(L"REFERÊNCIAS CITADAS\r\n",L"CITED REFERENCES\r\n",L"REFERENCIAS CITADAS\r\n"),GOLD,1);
 put(sources,linkCount?MINT:GOLD,0);put(L"\r\n",INK,0);clear(sources,len(sources));
 SetWindowTextW(ask,L"");if(withImage)attachmentOff();tip(TR(L"Pesquisa online ativa   •   WIN + H - Ditado do Windows",L"Web search on   •   WIN + H - Windows voice typing",L"Búsqueda activa   •   WIN + H - Dictado de Windows"));}
 if(error)showMood(7);else if(loginMode&&connected&&!db)beginJournal();
 if(storeError)issue();
 if(saveFail)tip(TR(L"Sessão em memória. O Windows não conseguiu salvá-la.",L"Session in memory. Windows could not save it.",L"Sesión en memoria. Windows no pudo guardarla."));
 pageFocus();
}
static void toggle(int id,int value,W*on,W*off){
 SetWindowTextW(ui[id],value?on:off);InvalidateRect(ui[id],0,1);
}
static void chooseLanguage(void);
static void chooseLanguage(void){
 Rect r;GetWindowRect(ui[15],&r);H m=CreatePopupMenu();if(!m)return;
 AppendMenuW(m,lang==0?8:0,1,L"Português (Brasil)");
 AppendMenuW(m,lang==1?8:0,2,L"English");
 AppendMenuW(m,lang==2?8:0,3,L"Español");
 int id=TrackPopupMenu(m,0x188,r.r,r.b+4,0,window,0);DestroyMenu(m);
 if(id<1||id>3)return;
 lang=id-1;save(L"Language",lang==1?L"en":lang==2?L"es":L"pt");
 SetWindowTextW(ui[15],TR(L"Português (Brasil)",L"English",L"Español"));
 SetWindowTextW(pass,connected?TR(L"Sair",L"Sign out",L"Salir"):TR(L"Entrar com ChatGPT",L"Continue with ChatGPT",L"Entrar con ChatGPT"));
 SetWindowTextW(ui[8],connected?TR(L"Atualizar lista",L"Reload list",L"Actualizar lista"):TR(L"Outra conta",L"Switch user",L"Otra cuenta"));
 SetWindowTextW(submitButton,connected&&!models?TR(L"Recarregar",L"Reload",L"Recargar"):TR(L"Enviar",L"Send",L"Enviar"));
 toggle(19,keep,TR(L"✓  Lembrar login",L"✓  Remember me",L"✓  Recordarme"),TR(L"Lembrar login",L"Remember me",L"Recordarme"));toggle(3,pinned,TR(L"✓  Fixado",L"✓  Pinned",L"✓  Fijado"),TR(L"Fixar no topo",L"Always on top",L"Siempre visible"));
 toggle(10,withImage,TR(L"×  Remover",L"×  Remove",L"×  Quitar"),TR(L"+  Imagem",L"+  Image",L"+  Imagen"));
 SetWindowTextW(ui[7],TR(L"Limites",L"Usage",L"Límites"));SetWindowTextW(ui[2],TR(L"Nova conversa",L"New chat",L"Nueva conversación"));
 SetWindowTextW(ui[5],TR(L"Calcular lucro",L"Calculate profit",L"Calcular beneficio"));SetWindowTextW(result,TR(L"Lucro líquido e ouro por hora",L"Net profit and gold per hour",L"Beneficio neto y oro por hora"));
 SetWindowTextW(ui[6],TR(L"Farm de ouro",L"Gold farming",L"Farmear oro"));SetWindowTextW(ui[11],TR(L"Colar print",L"Paste image",L"Pegar captura"));
 SetWindowTextW(ui[12],TR(L"Missões",L"Quests",L"Misiones"));SetWindowTextW(ui[13],TR(L"Talentos",L"Talents",L"Talentos"));SetWindowTextW(ui[14],TR(L"Equipamentos",L"Gear",L"Equipo"));
 if(welcome)intro();
 if(calculated)calc();
 tip(withImage?TR(L"Print colado. Escreva sua pergunta e confirme o envio.",L"Screenshot attached. Ask your question and confirm sending.",L"Captura adjunta. Escribe tu pregunta y confirma el envío."):TR(L"Pesquisa online ativa   •   WIN + H - Ditado do Windows",L"Web search on   •   WIN + H - Windows voice typing",L"Búsqueda activa   •   WIN + H - Dictado de Windows"));
 InvalidateRect(window,0,1);pageFocus();
}
static void command(int id){
 if(id==69){quickHelp();return;}
 if(id>=70&&id<=77)return;
 hintId=-1;explain(0);
 if(id==3){pinned=!pinned;SetWindowPos(window,(H)(N)(pinned?-1:-2),0,0,0,0,3);toggle(3,pinned,TR(L"✓  Fixado",L"✓  Pinned",L"✓  Fijado"),TR(L"Fixar no topo",L"Always on top",L"Siempre visible"));return;}
 if(id==7){ShellExecuteW(window,L"open",L"https://chatgpt.com/settings/usage",0,0,1);return;}
 if(busy)return;
 if(page==1&&(id==78||id==2||id==35||id==36||id==54||id==43||id==49)){
 static W nameEdit[120],memoEdit[1200];
 GetWindowTextW(ui[41],nameEdit,120);GetWindowTextW(ui[45],memoEdit,1200);
 int changed=!eq(nameEdit,hero.name)||!eq(memoEdit,hero.memo);
 clear(nameEdit,cap(nameEdit));clear(memoEdit,cap(memoEdit));
 if(changed&&!confirm(TR(L"Descartar as mudanças de nome e notas que ainda não foram salvas?",L"Discard unsaved changes to the name and notes?",L"¿Descartar cambios de nombre y notas sin guardar?")))return;}
 if(id==78){openPage(page==3?0:3);InvalidateRect(ui[78],0,0);return;}
 if(id>=79&&id<=86&&page==3){lesson=id-79;guideText();explain(id);return;}
 if(id==87&&page==3){
 W draft[2]={0};GetWindowTextW(ask,draft,2);
 int used=SendMessageW(ask,14,0,0);
 if(used+len(exercise(lesson))+2>5000){tip(TR(L"Encurte o rascunho antes de incluir a pergunta.",L"Shorten the draft before adding the question.",L"Acorta el borrador antes de añadir la pregunta."));return;}
 openPage(0);SendMessageW(ask,177,-1,-1);
 if(*draft)SendMessageW(ask,194,1,(N)L"\r\n");
 SendMessageW(ask,194,1,(N)exercise(lesson));SetFocus(ask);
 tip(TR(L"Revise o rascunho e complete os detalhes antes de enviar.",L"Check your draft and fill in details before sending.",L"Revisa el borrador y completa los detalles antes de enviar."));return;}
 if(id==89&&page==3){ShellExecuteW(window,L"open",TR(L"https://news.blizzard.com/pt-br/article/24315280/guia-para-novos-jogadores-boas-vindas-a-world-of-warcraft-forever",L"https://news.blizzard.com/en-us/article/24315280/new-players-starter-guide-welcome-to-world-of-warcraft-forever",L"https://news.blizzard.com/es-es/article/24315280/guia-de-iniciacion-para-nuevos-jugadores-te-damos-la-bienvenida-a-world-of-warcraft-forever"),0,0,1);return;}
 if(id>=35){extra(id);return;}
 if(id==1)submit();
 if(id==2){openPage(0);thread=0;collectGoal();count=0;clear(history[0],8*8200);SetWindowTextW(ask,L"");attachmentOff();intro();tip(TR(L"Nova conversa. Perfil mantido.",L"New chat. Profile kept.",L"Nuevo chat. Perfil conservado."));}
 if(id==4){
 if(connected)launch(4);
 else if(MessageBoxW(window,TR(L"O diário salva textos locais protegidos por usuário. Temporário não cria histórico. Desative a memória para omitir notas de outros chats. Em Limites, desative os créditos extras para ficar só na franquia. O app não verifica esse limite. A OpenAI receberá o perfil, pergunta, anexo selecionado e até quatro trocas anteriores. Toda pergunta solicita busca na web, que pode usar serviços externos.\n\nContinuar?",L"The local journal protects saved text per Windows user. Private chats are unsaved. Pause memory to omit cross-chat notes. Disable extra credits in Usage to stay within your allowance. This app cannot verify that limit. OpenAI receives your profile, question, attachment and up to four prior exchanges. Every question requests web search, which may use external services.\n\nContinue?",L"El diario protege textos locales por usuario. El modo temporal no guarda chats. Pausa la memoria para omitir notas de otros chats. Desactiva créditos extra en Límites para limitarte a tu cuota. La aplicación no comprueba el límite. OpenAI recibirá tu perfil, pregunta, adjunto y hasta cuatro intercambios previos. Cada pregunta solicita una búsqueda web que puede usar servicios externos.\n\n¿Continuar?"),TR(L"WoW Termina  •  Login pelo ChatGPT",L"WoW Termina  •  ChatGPT sign-in",L"WoW Termina  •  Acceso con ChatGPT"),0x124)==6)launch(1);}
 if(id==5)calc();
 if(id==8&&connected)launch(2);
 if(id==8&&!connected&&MessageBoxW(window,TR(L"Esquecer o vínculo local para outra conta?",L"Forget the local link to switch accounts?",L"¿Olvidar el vínculo local para cambiar de cuenta?"),L"WoW Termina",0x124)==6){discard();save(L"Client",L"");save(L"Subject",L"");endSession();tip(TR(L"Pronto para outro login.",L"Ready to sign in again.",L"Listo para iniciar sesión."));}
 if(id==10)attach();
 if(id==11)pasteImage(1);
 if(id==15){chooseLanguage();modelHint();panelText();updateName();if(page==2)previewLabels();hintId=-1;explain(0);}


 if(id==19){
 keep=!keep;toggle(19,keep,TR(L"✓  Lembrar login",L"✓  Remember me",L"✓  Recordarme"),TR(L"Lembrar login",L"Remember me",L"Recordarme"));
 if(!keep){discard();tip(TR(L"Login removido do disco. Sessão atual mantida.",L"Saved login removed. Current session kept.",L"Acceso guardado eliminado. Sesión actual activa."));}
 else if(connected){persist();tip(saveFail?TR(L"Falha ao guardar a sessão.",L"Could not save session.",L"No se pudo guardar la sesión."):TR(L"Login protegido pelo Windows neste usuário.",L"Windows protects this login for this user.",L"Windows protege el acceso para este usuario."));}
 else tip(TR(L"O próximo login será protegido pelo Windows neste usuário.",L"Windows will protect the next login for this user.",L"Windows protegerá el próximo acceso de este usuario."));}
 if(id==6||id==12||id==13||id==14){
 if(page){if(page==1&&!confirm(TR(L"Voltar à conversa sem salvar as edições?",L"Return to chat without saving edits?",L"¿Volver al chat sin guardar cambios?")))return;openPage(0);}
 W*p=id==6?TR(L"Como consigo mais ouro com meu nível e profissões? Sugira uma rota e como medir lucro por hora.",L"How can I earn more gold with my level and professions? Suggest a route and a way to measure profit per hour.",L"¿Cómo gano más oro con mi nivel y profesiones? Sugiere una ruta y cómo medir ganancias por hora."):id==12?TR(L"Como completo esta missão? Indique o próximo objetivo e o caminho. Missão: ",L"How do I complete this quest? Give the next objective and route. Quest: ",L"¿Cómo completo esta misión? Indica el próximo objetivo y la ruta. Misión: "):id==13?TR(L"Compare meus talentos e diga onde colocar os próximos pontos. Minha especialização é ",L"Compare talents and suggest where to put my next points. My spec is ",L"Compara talentos y recomienda dónde poner los próximos puntos. Mi especialización es "):TR(L"Compare estes equipamentos para meu personagem e explique qual vale mais a pena equipar: ",L"Compare this gear for my character and explain what to equip: ",L"Compara este equipo para mi personaje y explica qué elegir: ");
 SendMessageW(ask,177,-1,-1);SendMessageW(ask,194,1,(N)p);SetFocus(ask);}
}
static void promptUpdate(){
 static W msg[1800];W mb[28]={0};U tenth=(offer.size*10+524288)/1048576;
 decimal(mb,tenth/10);append(mb,28,lang==1?L".":L",");decimal(mb,tenth%10);
 msg[0]=0;add(msg,TR(L"Uma nova versão está disponível",L"An update is available",L"Hay una actualización disponible"));
 add(msg,L"\r\n\r\nv" CURRENT L"  →  ");add(msg,offer.tag);add(msg,L"     •     ");add(msg,mb);add(msg,L" MiB\r\n\r\n");
 if(*offer.notes){add(msg,offer.notes);add(msg,L"\r\n\r\n");}
 add(msg,TR(L"Salvar sua conversa antes de continuar é recomendado. O Termina vai fechar e reiniciar pelo atalho instalado. A cópia portátil, se usada, fica intacta.\r\n\r\nSim — Atualizar agora     Não — Lembrar na próxima abertura",
 L"Save your chat first. Termina will close and restart from the installation. A portable copy stays unchanged.\r\n\r\nYes — Update now     No — Remind me next launch",
 L"Guarda el chat antes de continuar. Termina se cerrará y reiniciará desde la instalación. La copia portátil no cambia.\r\n\r\nSí — Actualizar ahora     No — Recordar al abrir"));
 if(MessageBoxW(window,msg,L"WoW Termina",0x124)!=6)return;
 installing=1;controls(1);tip(TR(L"Baixando e verificando a atualização…",L"Downloading and checking update…",L"Descargando y verificando la actualización…"));
 H task=CreateThread(0,0,downloadRelease,0,0,0);
 if(task)CloseHandle(task);else PostMessageW(window,0x8021,0,0);
}
static N proc(H w,U msg,N a,N b){
 if(msg==275&&a==912){KillTimer(w,912);expression=busy?3:0;InvalidateRect(ui[35],0,0);return 0;}
 if(msg==0x8020){if(busy)pendingUpdate=1;else promptUpdate();return 0;}
 if(msg==0x8021&&installing){
  if(a&&runInstaller()){PostQuitMessage(0);return 0;}
  if(*setupPath){DeleteFileW(setupPath);RemoveDirectoryW(setupDir);}
  installing=0;controls(0);tip(TR(L"Atualização interrompida. Sua versão foi mantida. Tente novamente ao abrir.",L"Update stopped. Your version is unchanged. Retry at next launch.",L"Actualización interrumpida. Tu versión se conserva. Reintenta al abrir."));return 0;
 }
 if(msg==0x24){int*p=(int*)b;p[6]=950;p[7]=650;return 0;}

 if(msg==5&&a!=1){layout();return 0;}
 if(msg==15&&ready){paint();return 0;}
 if(msg==43&&b){drawButton((Draw*)b);return 1;}
 if(msg==0x138||msg==0x133||msg==0x135){
 H h=(H)b;U c=h==chat?DARK:h==result?PANEL:h==status||h==ui[70]&&!page?DARK:EDIT;
 SetBkColor((H)a,c);SetTextColor((H)a,h==ui[71]?GOLD:h==ui[70]||h==ui[77]||h==result?MINT:h==status?DIM:INK);return (N)(c==DARK?chatBrush:c==PANEL?back:editBrush);}
 if(msg==78){openLink(b);return 0;}
 if(msg==0x312&&a==74){

 if(IsIconic(w)||!IsWindowVisible(w)){ShowWindow(w,IsIconic(w)?9:5);SetForegroundWindow(w);pageFocus();}else ShowWindow(w,0);return 0;}

 if(msg==2){closeJournal();UnregisterHotKey(w,74);PostQuitMessage(0);return 0;}
 if(msg==0x8002&&busy){
 if(a==3)tip(TR(L"Validando o retorno do navegador…",L"Validating browser response…",L"Validando respuesta del navegador…"));
 if(a==5)tip(TR(L"Verificando identidade…",L"Checking identity…",L"Verificando identidad…"));
 if(a==9)tip(TR(L"Carregando modelos do plano…",L"Loading plan models…",L"Cargando modelos del plan…"));
 if(a==12)tip(TR(L"Renovando sessão…",L"Refreshing session…",L"Renovando sesión…"));
 return 0;}
 if(msg==0x8010&&busy){if(!firstAt)firstAt=GetTickCount64();put((W*)b,INK,0);return 0;}
 if(msg==0x8001&&busy){complete();if(pendingUpdate){pendingUpdate=0;PostMessageW(w,0x8020,0,0);}return 0;}
 if(msg==273&&(a&65535)==21&&(a>>16)==0x300&&page==1&&!who){GetWindowTextW(prof,profile,cap(profile));importLabel(profile);}
 if(msg==273&&!(a>>16)){command(a&65535);return 0;}
 return DefWindowProcW(w,msg,a,b);
}
#ifdef PROBE
#include "windows_test.h"
#endif
void start(void){
#ifdef PROBE
 ExitProcess(probe());
#endif
 W loc[12]={0};load(L"Language",loc,sizeof loc);lang=eq(loc,L"en")?1:eq(loc,L"es")?2:0;
 H single=CreateMutexW(0,0,L"Local\\WoWTermina040");
 if(single&&GetLastError()==183){MessageBoxW(0,TR(L"O WoW Termina já está aberto. Use Ctrl + Alt + T.",L"WoW Termina is already open. Use Ctrl + Alt + T.",L"WoW Termina ya está abierto. Usa Ctrl + Alt + T."),L"WoW Termina",64);ExitProcess(0);}
 struct {U style;N(*proc)(H,U,N,N);int cls,win;H inst,icon,cursor,brush;W*menu,*name;} wc;
 inst=GetModuleHandleW(0);back=CreateSolidBrush(PANEL);chatBrush=CreateSolidBrush(DARK);editBrush=CreateSolidBrush(EDIT);
 wc.style=3;wc.proc=proc;wc.cls=wc.win=0;wc.inst=inst;wc.icon=CreateIconFromResourceEx(iconData,iconEnd-iconData,1,0x30000,32,32,0);wc.cursor=LoadCursorW(0,(W*)32512);wc.brush=back;wc.menu=0;wc.name=L"WoWTermina04";
 if(!RegisterClassW(&wc))ExitProcess(1);
 window=CreateWindowExW(0,wc.name,L"WoW Termina    /    1.1.3 Beta",0x02cf0000,0x80000000,0,1040,700,0,0,inst,0);
 if(!window)ExitProcess(2);
 font=face(L"Calibri",18,400);strong=face(L"Calibri",16,700);small=face(L"Calibri",15,400);
 logo=face(L"Palatino Linotype",56,700);heroFont=face(L"Palatino Linotype",37,700);serif=face(L"Palatino Linotype",21,700);richFont=face(L"Calibri",18,400);
 pass=button(4,TR(L"Entrar com ChatGPT",L"Continue with ChatGPT",L"Entrar con ChatGPT"));button(7,TR(L"Limites",L"Usage",L"Límites"));button(8,TR(L"Outra conta",L"Switch user",L"Otra cuenta"));button(19,TR(L"Lembrar login",L"Remember me",L"Recordarme"));
 search=make(L"COMBOBOX",L"",20,0x210003,font);EnableWindow(search,0);make(L"STATIC",L"",77,0x201,small);modelHint();
 prof=field(21,3000,1);
 button(6,TR(L"Farm de ouro",L"Gold farming",L"Farmear oro"));button(12,TR(L"Missões",L"Quests",L"Misiones"));button(13,TR(L"Talentos",L"Talents",L"Talentos"));button(14,TR(L"Equipamentos",L"Gear",L"Equipo"));
 for(int i=0;i<4;i++)fields[i]=field(i+30,10,0);
 button(5,TR(L"Calcular lucro",L"Calculate profit",L"Calcular beneficio"));result=make(L"STATIC",TR(L"Lucro líquido e ouro por hora",L"Net profit and gold per hour",L"Beneficio neto y oro por hora"),34,0,small);
 button(3,TR(L"Fixar no topo",L"Always on top",L"Siempre visible"));reset=button(2,TR(L"Nova conversa",L"New chat",L"Nueva conversación"));
 if(LoadLibraryExW(L"Msftedit.dll",0,0x800))chat=make(L"RICHEDIT50W",L"",22,0x210844,richFont);
 rich=!!chat;
 if(rich){SendMessageW(chat,1091,0,DARK);SendMessageW(chat,1115,1,0);SendMessageW(chat,1093,0,0x4000000);SendMessageW(chat,1077,0,1000000);}
 else chat=make(L"EDIT",L"",22,0x210844,richFont);
 SendMessageW(chat,197,1000000,0);
 ask=field(23,5000,1);button(10,TR(L"+  Imagem",L"+  Image",L"+  Imagen"));button(11,TR(L"Colar print",L"Paste image",L"Pegar captura"));button(15,L"PT  /  EN  /  ES");submitButton=button(1,TR(L"Enviar",L"Send",L"Enviar"));
 hot=RegisterHotKey(window,74,0x4003,84);
 status=make(L"STATIC",hot?TR(L"Ctrl + Alt + T mostra ou oculta a janela.",L"Ctrl + Alt + T shows or hides the window.",L"Ctrl + Alt + T muestra u oculta la ventana."):TR(L"Atalho global ocupado. Use a barra de tarefas.",L"Shortcut unavailable. Use the taskbar.",L"Atajo ocupado. Usa la barra de tareas."),24,0,small);
 SetWindowTextW(ui[15],TR(L"Português (Brasil)",L"English",L"Español"));makePanels();ready=1;layout();ShowWindow(window,3);intro();openPage(2);
 H check=CreateThread(0,0,checkRelease,0,0,0);if(check)CloseHandle(check);
 if(restore()){openPage(0);keep=1;connected=1;toggle(19,1,TR(L"✓  Lembrar login",L"✓  Remember me",L"✓  Recordarme"),L"");launch(3);}
 struct {H hwnd;U msg;N wp,lp;U time;int x,y;U priv;} m;
 while(GetMessageW(&m,0,0,0)>0){
 if(m.msg==256&&m.wp==112){quickHelp();continue;}
 if(m.msg==512||m.msg==513){int i=m.hwnd==window?0:GetDlgCtrlID(m.hwnd);
 if(i!=70)explain(i==77?20:i>0&&i<90&&ui[i]==m.hwnd?i:0);}

 if(m.msg==256&&m.wp=='V'&&GetKeyState(17)<0&&!busy&&m.hwnd==ask&&pasteImage(0))continue;
 if(m.msg==256&&m.wp==13&&m.hwnd==ask&&GetKeyState(16)>=0){submit();continue;}
 if(m.msg==256&&m.wp==9&&IsDialogMessageW(window,&m)){H focus=GetFocus();explain(focus?GetDlgCtrlID(focus):0);continue;}
 TranslateMessage(&m);DispatchMessageW(&m);}
 ExitProcess(0);
}
