# WoW Termina · 1.1.3

**Novo na 1.1.3**  •  O botão **Primeiros passos** abre oito dicas locais sem login. **Preparar pergunta** acrescenta um rascunho editável. Só **Enviar** inicia uma consulta. Os atalhos e fundamentos seguem o [guia da Blizzard](https://news.blizzard.com/en-us/article/24315280/new-players-starter-guide-welcome-to-world-of-warcraft-forever). Os exemplos de treino e orçamento são sugestões do Termina.

As referências exibem a origem das citações devolvidas pelo modelo. O nome do site não valida cada afirmação. Confira edição, nível e data antes de gastar. Atualize o resumo quando mudar de personagem, equipamento, zona ou missão.

**Como usar**  •  Pressione **F1** para ver as instruções. Passe o mouse em um botão ou use **Tab** para ler a dica. Escolha **Usar guia**, entre com ChatGPT e abra **Histórico** para criar seu perfil. Para conversar sem salvar o chat localmente, use **Temporário**.

**Getting started**  •  Press **F1** for instructions. Hover or press **Tab** for hints. Select **Use guide**, sign in and open **History** to create a profile. Choose **Private** for no local chat history.

**Primeros pasos**  •  Pulsa **F1** para ver las instrucciones. Pasa el ratón o usa **Tab** para ver las pistas. Elige **Usar guía**, inicia sesión y abre **Historial** para crear tu perfil. Elige **Temporal** para no guardar chats locales.

**Versão de testes / Test build / Versión de prueba** · Windows 10/11 x64

[Downloads públicos / Releases](https://github.com/yanunsonstt-byte/WoW-Termina/releases) · [Builds de teste / Test builds](https://github.com/yanunsonstt-byte/WoW-Termina/actions)

## Português

Guia independente de WoW Forever. Cole um print com Ctrl + V e pergunte “Cheguei ao nível 36. Como abro contra três inimigos e protejo o curador?”. Escolha o guia, a profundidade e o estilo. O personagem e o diário são locais. O Termina não acompanha o jogo em tempo real.

**Já publicado na v1.0** — Perguntas com texto ou imagem, busca, calculadora e instalador. **Em teste na v1.1** — Diário por conta e personagem, quatro guias, comparação de tempos e instalação do addon no cliente. Esta branch não publica releases.

1. Feche o Termina e o jogo. Para a versão pública, baixe o arquivo com Setup em Releases. Para testar a v1.1, abra o último teste aprovado desta branch em Actions, baixe o artefato windows e extraia o arquivo WoW-Termina-Setup-1.1.3.exe. O instalador ainda não tem assinatura de editor.
2. Confira a pasta identificada. Selecione **Procurar** para escolher a pasta que contém o executável do jogo. Clique em **Instalar Termina**. Se aparecer **Addon pendente**, feche o jogo e use **Revisar pasta**. Se preferir instalar só o assistente, desmarque o addon. O destino do aplicativo é %LOCALAPPDATA%\Programs\WoW Termina. Para instalar o addon manualmente, copie WoWTermina para Interface\AddOns.
3. Escolha um retrato. Clique nas quatro opções abaixo para alternar estilo, profundidade, movimento e sugestões. Confirme e entre com ChatGPT pelo navegador. Confira o plano, as permissões e os limites em Limites. Não compartilhe códigos nem URLs de login.
4. No jogo, fora de combate, use /termina e Ctrl+C. Cole em Personagem, confira nome e reino e salve em Histórico. Use um perfil distinto por personagem. O resumo do addon inclui nome, classe, nível, facção, reino, zona, saldo e profissões quando disponíveis. Conforme o cliente, também pode incluir raça, subzona, especialização, pontos livres, armas, alvo inimigo e missão selecionada. Revise antes de colar. Edite antes de enviar.
5. Em Histórico, use Conversas para abrir o histórico. Digite texto no campo de busca para filtrar por título ou mensagem. Para mudar o título do chat aberto, digite o novo nome e use Renomear. Use Resumo para conferir o contexto salvo e Salvar para guardar suas notas. Nova conversa preserva o histórico.
6. Win + Shift + S recorta a tela. Ctrl + V cola no campo de pergunta. Win + H ativa o ditado do Windows. Enter envia e Shift + Enter quebra a linha. Ctrl + Alt + T mostra ou oculta o assistente.

### Dados e privacidade

Os dados do diário ficam em %LOCALAPPDATA%\WoWTermina\Data, separados por conta. Os textos usam a proteção DPAPI do usuário Windows. Não salvamos as imagens no histórico. Exportar cria um TXT sem proteção. Backup e restauração são locais e dependem do mesmo usuário Windows. Apagar chat ou perfil remove também o backup interno da conta. A desinstalação preserva o diário. Conversas da v1.0 que já foram fechadas não podem ser recuperadas.

Ao enviar, a OpenAI recebe o perfil informado (o campo de nome padrão do addon é omitido, mas textos livres, imagens e notas podem incluir nomes), a pergunta, o anexo confirmado, até quatro trocas recentes e, com memória ativa, as notas e um trecho da última pergunta de outro chat do personagem. Pausar memória omite essas notas e esse trecho. Temporário inicia um chat sem persistência e sem memória entre conversas. A busca pode envolver outros serviços. A consulta de versões usa o GitHub, sem dados de jogo. Confira preços e fontes. Não há conexão direta com a Casa de Leilões.

### Guias / Guides / Guías

![32 retratos de reação dos quatro guias](companions.jpg)

| Aliança / Alliance / Alianza | Horda / Horde |
|---|---|
| Aldren Ward · Humano · Human | Rokhanar Ironbrand · Orc |
| Naelira Moondew · Elfa noturna · Night elf | Vesper Graves · Renegada · Undead |

### Astra, Sol e outros modelos

A persona muda a voz, o estilo muda como o assunto é ensinado e o modelo processa a pergunta. Use **Tempo da IA** para consultar a latência local por modelo. Antes de três medições aparece o último tempo, depois a mediana das três últimas. Não há chamadas adicionais nem telemetria. A lista depende da conta.

| Caso | O que conferir antes de escolher |
|---|---|
| Missão rápida | Tempo até o primeiro texto, NPC e objetivo verificáveis |
| Rotação | Habilidades liberadas, abertura e emergência na especialização atual |
| Print | Compatibilidade com imagem e busca na mesma consulta, leitura correta do item |
| Farm | Preço unitário, origem dos dados, taxa e lucro líquido por hora |

Astra e Sol ainda não foram comparados em conta real. Não há vencedor confirmado. Para comparar, repita três vezes a mesma pergunta em chats novos, com o mesmo perfil, guia e estilo. Registre o nome exato, data, tempos, fontes, erros e uma resposta anonimizada por cenário. Uma recusa pode vir de uma permissão do plano.

## English

Independent WoW Forever companion. The public 1.0 release includes chat, screenshots and web search. This 1.1 test branch adds local journals, mentors, model timings and addon installation. Close the game, run Setup and confirm the client folder or deselect the addon. Sign in through the browser. Use /termina outside combat, copy and paste into Character. Check your details before sending. Save a separate profile per character in Journal. Select a portrait to choose teaching style and depth. Win + Shift + S takes a screenshot. Paste with Ctrl + V.

Journal text uses Windows DPAPI. Exports are unencrypted. Deleting a chat also deletes the account backup. Temporary chats are not stored. OpenAI receives the provided profile, prompt, confirmed image, up to four recent exchanges and, when enabled, notes and a prior question excerpt. Search can involve third parties. AI response time shows local timings, not quality scores. Check image support and sources. Astra and Sol have not been benchmarked. Usage depends on the plan. Never share login codes. Unsigned test build.

## Español

Guía independiente para WoW Forever. La versión pública 1.0 incluye chat, capturas y búsquedas. La rama 1.1 prueba el diario, los guías, los tiempos de respuesta y la instalación del addon. Cierra el juego, ejecuta Setup y elige la carpeta del cliente o desmarca el addon. Inicia sesión desde el navegador. Fuera de combate usa /termina, copia y pega en Personaje. Revisa los datos antes de enviarlos. Guarda un perfil por personaje en Diario. Pulsa el retrato para elegir estilo y profundidad. Recorta con Win + Shift + S y pega con Ctrl + V.

El diario usa DPAPI de Windows. Las exportaciones son texto sin cifrar. Eliminar un chat también borra la copia de la cuenta. El modo temporal no guarda chats. OpenAI recibe el perfil, la pregunta, la imagen confirmada, hasta cuatro intercambios y, si está activada la memoria, las notas y parte de una pregunta anterior. La búsqueda puede usar terceros. Tiempo de la IA muestra tiempos locales. Verifica imágenes y fuentes. Astra y Sol no se han comparado en una cuenta real. El uso depende del plan. Nunca compartas códigos. Versión de prueba sin firma.

## Development

Linux x86-64, GCC, GNU ld i386pep, libLLVM.so.19.1, libsqlite3, Python 3, Pillow, NSIS and Lua 5.4. Run bash test.sh, bash build.sh and python3 release.py. The client uses Windows system SQLite. The Windows job runs a separate database probe, then verifies installation and addon updates on a mock client. This workflow only builds test artifacts.
