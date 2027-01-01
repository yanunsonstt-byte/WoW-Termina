extern B faces[];
extern N SetTimer(H,N,U,H);
extern int KillTimer(H,N),GetSaveFileNameW(Dialog*);
extern void GetLocalTime(unsigned short*);
static int page,activeRow,firstPick;
static W* mood(){
 switch(expression){
 case 1:return TR(L"Boas-vindas",L"Welcome",L"Bienvenida");
 case 2:return TR(L"Escutando",L"Listening",L"Escuchando");
 case 3:return TR(L"Pesquisando",L"Researching",L"Investigando");
 case 4:return TR(L"Ensinando",L"Teaching",L"Enseñando");
 case 5:return TR(L"Apoio",L"Encouragement",L"Ánimo");
 case 6:return TR(L"Vitória!",L"Victory!",L"¡Victoria!");
 case 7:return TR(L"Atenção",L"Attention",L"Atención");
 default:return TR(L"Meu guia",L"My guide",L"Mi guía");
 }}
static void faceAt(H dc,int x,int y,int whoId,int state){
 int info[12]={40,256,-512,0x180001};
 SetStretchBltMode(dc,3);
 StretchDIBits(dc,x,y,64,64,(state%4)*64,(7-whoId*2-state/4)*64,64,64,faces,info,0,0x00cc0020);
}
static void showMood(int id){
 expression=id;InvalidateRect(ui[35],0,0);
 if(id)SetTimer(window,912,id==2?950:2800,0);
}
static void paintGuide(Draw*d){
 int w=d->rc.r,x=12;
 trim(d->dc,0,0,w,68,d->state&16?GOLD:LINE,PANEL);
 if(hero.motion!=2){faceAt(d->dc,3,2,hero.guide,hero.motion==1?0:expression);x=76;}
 text(d->dc,x,5,w-x-4,30,serif,guides[hero.guide],GOLD,0);
 text(d->dc,x,35,w-x-4,26,small,mood(),MINT,0);
}
static void updateName();
static void panelText(){
 #define LABEL(i,a,b,c) SetWindowTextW(ui[i],TR(L##a,L##b,L##c))
 LABEL(36,"Diário","Journal","Diario");LABEL(37,"Comparar IA","Compare AI","Comparar IA");
 LABEL(40,"Nome e reino","Name and realm","Nombre y reino");LABEL(42,"Criar perfil","Create profile","Crear perfil");
 LABEL(43,"Trocar perfil","Switch hero","Cambiar perfil");
 LABEL(44,"Memória editável • contexto enviado","Editable memory • shared context","Memoria editable • contexto enviado");
 LABEL(46,"Salvar","Save","Guardar");LABEL(47,"Buscar ou renomear","Search or rename","Buscar o renombrar");
 LABEL(49,"Conversas","Chats","Conversaciones");LABEL(50,"Renomear","Rename","Renombrar");
 LABEL(51,"Exportar","Export","Exportar");LABEL(52,"Excluir chat","Delete chat","Borrar chat");
 LABEL(53,"Excluir perfil","Delete profile","Borrar perfil");LABEL(54,"Voltar","Back","Volver");
 LABEL(68,"Resumo","Summary","Resumen");LABEL(55,"Backup","Backup","Copia");LABEL(56,"Restaurar","Restore","Restaurar");
 LABEL(57,"Escolha um guia e clique nas opções abaixo para ajustá-lo.","Pick a guide and click the options below to customize.","Elige una guía y pulsa las opciones para personalizarla.");
 for(int i=0;i<4;i++)SetWindowTextW(ui[58+i],guides[i]);
 LABEL(62,"Estilo","Style","Estilo");LABEL(63,"Detalhe","Depth","Detalle");
 LABEL(64,"Retrato","Portrait","Retrato");LABEL(65,"Sugestões","Suggestions","Sugerencias");
 LABEL(66,"Confirmar","Confirm","Confirmar");
 SetWindowTextW(ui[38],temporary?TR(L"Encerrar privado",L"Exit private",L"Salir de privado"):TR(L"Temporário",L"Private",L"Temporal"));
 SetWindowTextW(ui[39],hero.noMemo?TR(L"Ativar memória",L"Enable memory",L"Activar memoria"):TR(L"Pausar memória",L"Pause memory",L"Pausar memoria"));
 #undef LABEL
}
static Hero preview;
static int selected;
static W* styleText(int n){
 switch(n){
 case 0:return TR(L"Guia de Azeroth",L"Azeroth guide",L"Guía de Azeroth");
 case 1:return TR(L"Mestre de classe",L"Class teacher",L"Maestro de clase");
 case 2:return TR(L"Taverna",L"Tavern",L"Taberna");
 default:return TR(L"Estrategista",L"Strategist",L"Estratega");}}
static void previewLabels(){
 SetWindowTextW(ui[62],styleText(preview.style));
 SetWindowTextW(ui[63],preview.depth==0?TR(L"Passo a passo",L"Step by step",L"Paso a paso"):preview.depth==1?TR(L"Direto",L"Direct",L"Directo"):TR(L"Avançado",L"Advanced",L"Avanzado"));
 SetWindowTextW(ui[64],preview.motion==0?TR(L"Reações",L"Reactions",L"Reacciones"):preview.motion==1?TR(L"Estático",L"Static",L"Estático"):TR(L"Sem retrato",L"No portrait",L"Sin retrato"));
 SetWindowTextW(ui[65],preview.quiet?TR(L"Sem sugestões",L"No tips",L"Sin consejos"):TR(L"Com sugestões",L"Tips on",L"Con consejos"));
 W *s=selected==0?TR(L"Vamos treinar juntos, uma decisão de cada vez.",L"One decision at a time. Let's practice.",L"Entrenemos juntos, paso a paso."):
 selected==1?TR(L"Observe a mudança de alvo. Ela deixa pistas.",L"Watch for a target change. It leaves clues.",L"Observa el cambio de objetivo. Deja pistas."):
 selected==2?TR(L"Boa! Agora vamos repetir essa abertura.",L"Good! Now repeat that opener.",L"¡Bien! Repite esa apertura."):
 TR(L"Todos vivos? Excelente resultado para o experimento.",L"Everyone alive? A fine experiment.",L"¿Todos vivos? Excelente experimento.");
 SetWindowTextW(ui[67],s);
 for(int i=58;i<=61;i++)InvalidateRect(ui[i],0,1);
}
static void card(Draw*d){
 int k=d->id-58,w=d->rc.r;
 trim(d->dc,0,0,w,d->rc.b,k==selected?GOLD:LINE,k==selected?EDIT:PANEL);
 faceAt(d->dc,(w-64)/2,6,k,k==selected?6:0);
 text(d->dc,2,72,w-4,22,small,guides[k],INK,1);
 text(d->dc,2,95,w-4,19,small,k<2?TR(L"Aliança",L"Alliance",L"Alianza"):TR(L"Horda",L"Horde",L"Horda"),k<2?MINT:GOLD,1);
}
static void panelLayout(){
 int l=mid+18,w=span-36,y=topY+98,q=w/4;
 place(35,l,topY+19,w-300,68);place(36,x1-311,topY+54,136,31);place(37,x1-163,topY+54,145,31);
 place(38,mid+271,ch-81,135,34);
 place(40,l,y,w/2,20);place(41,l,y+21,w/2-6,28);place(42,l+2*q,y+21,q-5,28);place(43,l+3*q,y+21,q,28);
 place(44,l,y+53,w-150,22);place(45,l,y+78,w-147,60);
 place(39,l+w-141,y+78,141,28);place(46,l+w-141,y+110,141,28);
 place(47,l,y+142,w-5,20);place(48,l,y+164,2*q-6,26);place(49,l+2*q,y+164,q-4,26);place(50,l+3*q,y+164,q,26);
 place(68,l+3*q,y+200,q-5,28);place(51,l,y+200,q-5,28);place(52,l+q,y+200,q-5,28);place(53,l+2*q,y+200,q-5,28);
 place(54,l+3*q,y+235,q,28);place(55,l,y+235,q-5,28);place(56,l+q,y+235,q-5,28);
 place(57,l,y,w,26);for(int j=0;j<4;j++){place(58+j,l+j*q,y+32,q-5,118);place(62+j,l+j*q,y+191,q-5,31);}
 place(67,l,y+155,w,30);place(66,l+2*q,y+235,q-5,28);
}
static void openPage(int p){
 page=p;
 if(p==1){SetWindowTextW(ui[41],hero.name);SetWindowTextW(ui[45],hero.memo);SetWindowTextW(ui[48],L"");}
 if(p==2){selected=hero.guide;preview.style=hero.style;preview.depth=hero.depth;preview.motion=hero.motion;preview.quiet=hero.quiet;}
 panelText();updateName();if(p==2)previewLabels();
 for(int i=39;i<=68;i++)ShowWindow(ui[i],(p==1&&(i<=56||i==68))||(p==2&&(i==54||(i>=57&&i<=67)))?5:0);
 ShowWindow(chat,p?0:5);
 SetFocus(p==1?ui[41]:p==2?ui[58+selected]:ask);
}
static void makePanels(){
 for(int i=35;i<=68;i++){
 if(i==41||i==45||i==48)field(i,i==41?119:i==45?1199:95,i==45);
 else if(i==40||i==44||i==47||i==57||i==67)make(L"STATIC",L"",i,0,small);
 else button(i,L"");}
 openPage(0);
}
