// No telemetry. The last three timings stay in memory and are cleared at logout.
typedef struct{W slug[180];U first[3],end[3],n;} Timing;
static Timing timings[50];
static N sentAt,firstAt;
static U median(U*a){
 U x=a[0],y=a[1],z=a[2];return x<y?(z<x?x:z>y?y:z):(z<y?y:z>x?x:z);
}
static void addTime(){
 if(temporary||!sentAt)return;
 N now=GetTickCount64();
 for(int i=0;i<50;i++){
 Timing*t=&timings[i];if(*t->slug&&!eq(t->slug,slugs[choice]))continue;
 COPY(t->slug,slugs[choice]);int j=t->n++%3;t->first[j]=(firstAt?firstAt:now)-sentAt;t->end[j]=now-sentAt;break;}
 sentAt=0;
}
static void infoModel(){
 static W msg[2600];W temp[100];int k=SendMessageW(search,327,0,0);
 COPY(msg,TR(L"Modelos disponíveis conforme sua conta. Compare Astra, Sol e outras opções com a mesma pergunta. Para prints, o modelo precisa aceitar imagem com busca. Para rotações, confira nível e fontes. Não há ranking validado.",L"Models depend on your account. Compare Astra, Sol and other options using the same question. Screenshots need image and search support. Check level and sources for rotations. No verified ranking.",L"Los modelos dependen de tu cuenta. Compara Astra, Sol y otras opciones con la misma pregunta. Las capturas requieren imagen y búsqueda. Verifica nivel y fuentes. No hay clasificación validada."));
 if(k>=0&&k<models){add(msg,L"\r\n\r\n");add(msg,names[k]);}
 add(msg,TR(L"\r\nSessão • primeira resposta / total (ms). Mediana das últimas 3 ou última medição.",L"\r\nSession • first text / total (ms). Median of last 3 or last measurement.",L"\r\nSesión • inicio / total (ms). Mediana de las últimas 3 o última medición."));
 for(int i=0;i<50;i++){
 Timing*t=&timings[i];if(!t->n)continue;int j=(t->n-1)%3;
 add(msg,L"\r\n");add(msg,t->slug);add(msg,L"   ");temp[0]=0;decimal(temp,t->n>=3?median(t->first):t->first[j]);add(msg,temp);
 add(msg,L" / ");temp[0]=0;decimal(temp,t->n>=3?median(t->end):t->end[j]);add(msg,temp);add(msg,L" ms");}
 MessageBoxW(window,msg,L"WoW Termina",0);
}
