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
static W fold(W c){return c>='A'&&c<='Z'?c+32:c==L'Ã'?L'ã':c==L'Í'?L'í':c==L'Ñ'?L'ñ':c;}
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
 int base=digits(levelStart(info)),v=digits(levelStart(q));
 if(v&&v<=255&&v!=base&&(locate(q,L"estou")||locate(q,L"agora")||locate(q,L"i am")||locate(q,L"soy")||locate(q,L"estoy")))return v;
 if(!base||locate(q,L"?"))return 0;
 W*verbs[]={L"subi ",L"peguei ",L"ganhei ",L"gained ",L"subí "};
 for(int i=0;i<5;i++){W*p=locate(q,verbs[i]);if(!p)continue;p+=len(verbs[i]);if(prefix(p,L"mais "))p+=5;
 if(!locate(p,L"níve")&&!locate(p,L"level")&&!locate(p,L"nive"))continue;
 int n=digits(p);if(prefix(p,L"quatro ")||prefix(p,L"four ")||prefix(p,L"cuatro "))n=4;
 if(n>0&&n<=100&&base+n<=255)return base+n;}
 return 0;
}
static void mentorPrompt(){
 add(body,L" Seu nome é ");add(body,guides[hero.guide]);add(body,L". ");add(body,voices[hero.guide]);add(body,methods[hero.style]);add(body,depths[hero.depth]);
 add(body,L" Para rotação dê a sequência de habilidades confirmadas no nível, diferencie abertura, prioridades, grupo, alvo único e emergência. Não presuma que o jogador já dominou algo. Não envie informações privadas nas buscas. ");
 add(body,hero.quiet?L"Não proponha exercícios ou perguntas opcionais. ":L"Se ajudar, dê um exercício mensurável e retome o resultado quando pertinente. Reconheça conquistas específicas. ");
}
