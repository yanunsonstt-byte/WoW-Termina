static W *guides[]={L"Aldren Ward",L"Naelira Moondew",L"Rokhanar Ironbrand",L"Vesper Graves"};
static W *voices[]={
 L"Humano instrutor da guarda, paciente. Ensine uma decisão por vez com exemplos.",
 L"Sentinela elfa noturna, calma e precisa. Ensine a observar sinais visuais.",
 L"Orc veterano da arena. Fale diretamente, celebre treino e persistência sem humilhar.",
 L"Renegada boticária. Compare tentativas com humor seco, sem piadas diante de frustração."};
static W *methods[]={L"Acompanhe a jornada e reconheça progressos confirmados.",L"Ensine prioridades e proponha um treino curto.",L"Converse como colega de taverna, com humor gentil.",L"Compare números, custos, riscos e eficiência."};
static W *depths[]={L"Passo a passo, explique termos de jogo.",L"Resposta direta e breve.",L"Avançado, detalhe mecânicas, limites e exceções."};
typedef struct{W name[120],info[3002],memo[1200];int guide,style,depth,motion,quiet,noMemo;} Hero;
static Hero hero;
static int temporary,expression=1;
static W previousGoal[300];
static W fold(W c){return c>='A'&&c<='Z'?c+32:(c>=192&&c<=222&&c!=215)?c+32:c;}
static W* locate(W*s,const W*t){
 for(;*s;s++){int i=0;while(t[i]&&s[i]&&fold(s[i])==fold(t[i]))i++;if(!t[i])return s;}
 return 0;
}
static int reaction(W*q){
 if(locate(q,L"mas falh")||locate(q,L"quase")||locate(q,L"não consegui")||locate(q,L"nao consegui")||locate(q,L"não deu")||locate(q,L"morri")||locate(q,L"failed")||locate(q,L"almost")||locate(q,L"didn't")||locate(q,L"no pude")||locate(q,L"casi")||locate(q,L"no lo logré"))return 5;
 if(locate(q,L"dificuldade")||locate(q,L"não sei")||locate(q,L"não entendi")||locate(q,L"stuck")||locate(q,L"no sé"))return 2;
 if(locate(q,L"consegui")||locate(q,L"deu certo")||locate(q,L"it worked")||locate(q,L"i did it")||locate(q,L"lo logré")||locate(q,L"funcionó"))return 6;
 return 4;
}
static int digits(W*p){if(!p)return 0;int v=0;while(*p>='0'&&*p<='9'&&v<1000)v=v*10+*p++-'0';return v;}
static W* levelStart(W*s){
 W*t[]={L"Nível=",L"Level=",L"Nivel=",L"nível ",L"nivel ",L"level ",L"lvl "};
 for(int i=0;i<7;i++){W*p=locate(s,t[i]);if(p)return p+len(t[i]);}return 0;
}
static int proposed(W*q,W*info){
 // Never update the character from an enemy level, a requirement or a profession.
 int base=digits(levelStart(info));
 W*intro[]={L"estou no nível ",L"estou no nivel ",L"estou nível ",L"estou nivel ",L"estou lvl ",L"cheguei ao nível ",L"meu nível é ",L"i am level ",L"i'm level ",L"i reached level ",L"soy nivel ",L"estoy en el nivel ",L"eu estou no nível ",L"estou no level "};
 q=ws(q);
 if(prefix(q,L"agora "))q+=6;
 for(U i=0;i<cap(intro);i++)if(locate(q,intro[i])==q){
 W*p=q+len(intro[i]);int v=digits(p);while(*p>='0'&&*p<='9')p++;
 if(*p==' '&&(locate(p,L" de ")==p||locate(p,L" em ")==p||locate(p,L" in ")==p))return 0;
 return v>0&&v<=255&&v!=base?v:0;}
 if(!base||locate(q,L"?"))return 0;
 W*verbs[]={L"subi ",L"peguei ",L"ganhei ",L"gained ",L"subí ",L"i gained "};
 for(U i=0;i<cap(verbs);i++){
 if(locate(q,verbs[i])!=q)continue;
 W*p=q+len(verbs[i]);if(prefix(p,L"mais "))p+=5;
 int n=digits(p);
 if(prefix(p,L"quatro ")||prefix(p,L"cuatro ")){n=4;p+=6;}
 else if(prefix(p,L"four ")){n=4;p+=4;}
 else while(*p>='0'&&*p<='9')p++;
 if(!prefix(p,L" níveis")&&!prefix(p,L" levels")&&!prefix(p,L" niveis")&&!prefix(p,L" niveles"))return 0;
 if(locate(p,L" de ")||locate(p,L" em ")||locate(p,L" in "))return 0;
 if(n>0&&n<=100&&base+n<=255)return base+n;}
 return 0;
}
static void mentorPrompt(){
 add(body,L"Critério comum aos quatro guias. A precisão vem antes da personalidade. Comece pela decisão ou próxima ação, sem saudação, encenação, bordão, lore ou autoapresentação. A persona só altera o tom. Não finja estar vendo o jogo. ");
 add(body,L"Seu nome é ");add(body,guides[hero.guide]);add(body,L". ");add(body,voices[hero.guide]);add(body,L" ");add(body,methods[hero.style]);add(body,L" ");add(body,depths[hero.depth]);add(body,L" ");
 add(body,L"Se for iniciante, traduza cada sigla quando surgir. Em problemas práticos, explique como saber se funcionou. Se já tentou e falhou, use o resultado para distinguir causas e mude o próximo teste. Não repita passos que falharam. ");
 add(body,hero.quiet?L"Não proponha exercícios ou perguntas opcionais. ":L"Só se útil, proponha um teste curto com resultado observável. ");
}
