// Local coaching cards. No API call, saved chat or clipboard read on selection.
// Mechanics and default keys: Blizzard Forever starter guide 24315280.
// Coaching suggestions are exercises, not game rules or guaranteed loot.
static int lesson;
static W*topic(int i){
 switch(i){
 case 0:return TR(L"Onde upar",L"Where to level",L"Dónde subir");
 case 1:return TR(L"Missão travada",L"Stuck on a quest",L"Misión atascada");
 case 2:return TR(L"1ª masmorra",L"First dungeon",L"1.ª mazmorra");
 case 3:return TR(L"Rotação",L"Rotation",L"Rotación");
 case 4:return TR(L"Montaria",L"Mount",L"Montura");
 case 5:return TR(L"Profissões",L"Professions",L"Profesiones");
 case 6:return TR(L"Equipamento",L"Gear",L"Equipo");
 default:return TR(L"Morri de novo",L"I keep dying",L"Muero mucho");
 }}
static W*advice(int i){
 switch(i){
 case 0:return TR(L"Abra o mapa (M) e procure dois objetivos próximos. Faça primeiro um que permita enfrentar um inimigo por vez. Se precisar parar para recuperar vida a cada luta, teste uma área mais fácil antes de trocar de continente.",
 L"Open the map (M) and find two nearby objectives. Start with one where you can fight one enemy at a time. If you need to recover after every fight, try an easier area before crossing continents.",
 L"Abre el mapa (M) y busca dos objetivos cercanos. Empieza por uno que permita luchar contra un enemigo a la vez. Si necesitas descansar tras cada combate, prueba una zona más fácil.");
 case 1:return TR(L"Selecione a missão no diário e leia o verbo do objetivo. Se ele pede para usar um item, matar o alvo pode não contar. Ative o rastreamento, confira o mapa (M) e veja se o contador muda após uma tentativa. Antes de abandonar, confira se há uma etapa anterior.",
 L"Select the quest and check the action verb. Killing a target may not count when an item is required. Track the quest, check the map (M) and watch the counter after one attempt. Check prerequisites before abandoning it.",
 L"Selecciona la misión y lee el verbo del objetivo. Matar al enemigo puede no contar si hace falta usar un objeto. Activa el seguimiento, mira el mapa (M) y revisa el contador tras un intento. Comprueba los requisitos antes de abandonarla.");
 case 2:return TR(L"Avise que é sua primeira vez e combine um alvo. Se for tanque, espere o curador estar pronto e atraia só um grupo. Se for curador, combine um sinal de pausa. Se você causa dano, espere o tanque começar e ataque o alvo combinado. Se outro grupo entrar, avise e fique perto da equipe.",
 L"Say it is your first run and agree on a target. Tanks, wait for the healer and pull one group. Healers, agree on a pause signal. Damage dealers, let the tank start and focus the agreed target. If another pack joins, alert the group and stay together.",
 L"Avisa que es tu primera vez y acordad un objetivo. Como tanque, espera al sanador y atrae un solo grupo. Como sanador, acuerda una señal de pausa. Si haces daño, espera al tanque y ataca el objetivo acordado. Si llega otro grupo, avisa y mantente cerca.");
 case 3:return TR(L"Abra o livro de habilidades (P). Separe o golpe que inicia a luta, a habilidade de uso frequente e uma defesa. Leia custos e requisitos antes de montar a barra. Teste em um inimigo fácil e observe em que momento falta recurso. Se faltar uma habilidade, confira o instrutor de classe.",
 L"Open your spellbook (P). Find an opener, a repeatable ability and a defensive option. Check costs and requirements. Test on an easy enemy and note when you run out of resources. Check the class trainer for missing skills.",
 L"Abre el libro de hechizos (P). Busca una apertura, una habilidad frecuente y una defensa. Revisa costes y requisitos. Prueba con un enemigo fácil y observa cuándo te faltan recursos. Consulta al instructor si te falta una habilidad.");
 case 4:return TR(L"Confira separadamente o preço do treino e da montaria para seu personagem. Some os dois, desconte seu saldo e reserve o que falta antes de comprar melhorias. Se a arma custa 5 de ouro e seu lucro é de 2 por hora, a compra adia a meta em 2 h 30, se o ritmo continuar igual.",
 L"Check training and mount prices separately for your character. Add them and subtract your balance. If a weapon costs 5 gold and your net income is 2 per hour, buying it delays your goal by 2 h 30 at the same rate.",
 L"Consulta por separado el precio del entrenamiento y la montura. Súmalos y resta tu saldo. Si un arma cuesta 5 de oro y ganas 2 netos por hora, comprarla retrasa tu meta 2 h 30 si mantienes el ritmo.");
 case 5:return TR(L"Abra Profissões (K) e confira sua perícia e os ingredientes da receita. Compare quanto receberia vendendo os materiais com o valor do produto, já descontadas as taxas. Faça uma coleta de 15 minutos e use a calculadora à esquerda. Um anúncio ainda não é uma venda.",
 L"Open Professions (K) and check your skill and recipe ingredients. Compare selling materials with selling the crafted item after fees. Gather for 15 minutes and use the calculator on the left. A listing is not a sale.",
 L"Abre Profesiones (K) y revisa tu habilidad e ingredientes. Compara vender los materiales con vender el producto tras las tasas. Recolecta 15 minutos y usa la calculadora de la izquierda. Un anuncio no equivale a una venta.");
 case 6:return TR(L"Compare as descrições dos dois itens. Antes de trocar, veja se a nova arma tira seu escudo, muda a perícia usada ou impede alguma habilidade. Para avaliar a troca, compare os dois conjuntos completos na mesma função. Envie uma captura com as duas descrições.",
 L"Compare both tooltips. Check whether a weapon removes your shield, changes weapon skill or blocks an ability. Compare both full setups in the same role. Attach a screenshot of both tooltips.",
 L"Compara las dos descripciones. Comprueba si el arma te quita el escudo, cambia la habilidad de arma o impide usar una facultad. Compara los conjuntos en la misma función y adjunta una captura de ambos.");
 default:return TR(L"Se estiver como fantasma, procure o marcador do corpo no mapa (M). Ressuscitar no cemitério com o anjo pode danificar o equipamento e causar uma penalidade. Ao voltar, recupere vida, evite patrulhas e teste um inimigo isolado antes de repetir a luta.",
 L"As a ghost, find the corpse marker on the map (M). Using the Spirit Healer can cost durability and apply a penalty. Recover health, avoid patrols and try one isolated enemy before repeating the fight.",
 L"Si eres un fantasma, busca tu cuerpo en el mapa (M). Resucitar con el ángel puede dañar el equipo y aplicar una penalización. Recupera salud, evita patrullas y prueba contra un enemigo aislado.");
 }}
static W*exercise(int i){
 switch(i){
 case 0:return TR(L"Com meu nível, facção e zona, onde devo upar agora? Dê uma rota curta, como chegar e quando trocar de área.",L"Based on my level, faction and zone, where should I level? Give a short route and when to move on.",L"Según mi nivel, facción y zona, ¿dónde subo ahora? Dame una ruta corta y cuándo cambiar.");
 case 1:return TR(L"Identifique a etapa da missão pelo perfil ou print. O que faço, onde e como sei que contou? Já tentei o seguinte. ",L"Identify the quest step from my profile or screenshot. What do I do, where and how do I check progress? I tried ",L"Identifica la etapa por mi perfil o captura. ¿Qué hago, dónde y cómo lo compruebo? Ya intenté ");
 case 2:return TR(L"É minha primeira masmorra. Oriente a preparação, o primeiro grupo e o que fazer se algo der errado. Minha função e a masmorra são ",L"Guide me through my first dungeon, the first group and a recovery plan. My role and dungeon are ",L"Guíame en mi primera mazmorra, el primer grupo y cómo corregir errores. Mi función y la mazmorra son ");
 case 3:return TR(L"Ensine a rotação no meu nível, com abertura, prioridades, defesa e um teste curto. Separe um alvo de vários. Minha especialização é ",L"Teach a rotation for my level with opener, priorities, defense and a short test. Compare single and multiple targets. My spec is ",L"Enséñame la rotación a mi nivel, apertura, prioridades, defensa y una prueba. Compara uno y varios objetivos. Mi especialización es ");
 case 4:return TR(L"Quanto falta para treino e montaria com meu saldo? Explique o que vale comprar agora e o que pode esperar. Use preços verificáveis.",L"How much more do I need for riding and a mount? What can wait? Use verifiable prices.",L"¿Cuánto me falta para entrenamiento y montura? ¿Qué compras pueden esperar? Usa precios verificables.");
 case 5:return TR(L"Com minhas profissões e perícias, vale mais fabricar ou vender materiais? Compare custo por unidade e lucro líquido por hora.",L"Given my professions and skill levels, compare crafting with selling materials, including unit cost and net profit per hour.",L"Con mis profesiones y habilidades, compara fabricar y vender materiales, coste unitario y beneficio neto por hora.");
 case 6:return TR(L"Compare o equipamento atual com o do print para minha função. Mostre o que ganho e perco com a troca.",L"Compare my current gear to the screenshot for my role. What do I gain and lose?",L"Compara mi equipo con la captura según mi función. ¿Qué gano y qué pierdo?");
 default:return TR(L"Ajude a descobrir por que morri. Dê um teste por vez e como saber se funcionou. O que aconteceu foi ",L"Help diagnose my death. Give one test at a time and how to check it. What happened was ",L"Ayúdame a entender por qué morí. Dame una prueba a la vez y cómo verificarla. Lo que pasó fue ");
 }}
static void guideText(){
 SetWindowTextW(ui[78],TR(L"Primeiros passos",L"Getting started",L"Primeros pasos"));
 if(page!=3)return;
 SetWindowTextW(ui[57],TR(L"Escolha uma dificuldade para ver uma dica sem usar a IA.",L"Choose a topic for a tip without using AI.",L"Elige un tema para ver un consejo sin usar la IA."));
 for(int i=0;i<8;i++){SetWindowTextW(ui[79+i],topic(i));InvalidateRect(ui[79+i],0,0);}
 SetWindowTextW(ui[87],TR(L"Preparar pergunta",L"Draft question",L"Preparar pregunta"));
 SetWindowTextW(ui[88],advice(lesson));
 SetWindowTextW(ui[71],TR(L"Quer uma dica para o seu personagem?",L"Want advice for your character?",L"¿Quieres un consejo para tu personaje?"));
 SetWindowTextW(ui[72],TR(L"Use /termina no jogo e cole o resumo em Personagem. Prepare a pergunta, revise e envie. Os atalhos citados são os padrões do jogo.",L"Paste your /termina summary into Character. Draft a question, review it and send. Shortcuts shown are game defaults.",L"Pega el resumen de /termina en Personaje. Prepara la pregunta, revísala y envíala. Se muestran los atajos predeterminados."));
}
