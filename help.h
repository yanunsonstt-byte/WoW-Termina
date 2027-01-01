// Short, local hints. Keep status and errors visible independently.
static const W* hint(int id){
 switch(id){
 case 1:return connected&&!models?TR(L"Tenta carregar os modelos de novo.",L"Retry loading models.",L"Vuelve a cargar los modelos."):TR(L"Envia sua pergunta, perfil e anexo à OpenAI.",L"Send your question, profile and attachment to OpenAI.",L"Envía pregunta, perfil y adjunto a OpenAI.");
 case 2:return TR(L"Começa do zero no mesmo perfil. Limpa o rascunho e o anexo.",L"Start fresh on this profile. Clears draft and attachment.",L"Empieza de cero en este perfil. Borra borrador y adjunto.");
 case 3:return TR(L"Mantém o Termina sobre as outras janelas. Clique de novo para soltar.",L"Keep Termina above other windows. Click again to unpin.",L"Mantiene Termina encima de otras ventanas. Pulsa de nuevo para soltar.");
 case 4:return connected?TR(L"Encerra a sessão e mantém seu histórico local.",L"Sign out and keep local history.",L"Cierra la sesión y conserva el historial local."):TR(L"Abre o navegador para entrar. Volte aqui depois de autorizar.",L"Sign in through your browser, then come back here.",L"Inicia sesión en el navegador y vuelve aquí.");
 case 5:return TR(L"Desconta taxa e custos da venda e calcula o lucro por hora.",L"Subtract costs and fees and calculate profit per hour.",L"Resta costes y tasa y calcula la ganancia por hora.");
 case 6:case 12:case 13:case 14:return TR(L"Insere uma pergunta pronta. Edite antes de enviar.",L"Insert a sample question. Edit it before sending.",L"Inserta una pregunta. Edítala antes de enviar.");
 case 7:return TR(L"Abre o uso do plano e os créditos no navegador.",L"Open plan usage and credits in your browser.",L"Abre el uso del plan y los créditos en el navegador.");
 case 8:return connected?TR(L"Atualiza a lista de modelos disponíveis na conta.",L"Refresh available models for this account.",L"Actualiza los modelos disponibles de la cuenta."):TR(L"Esquece a conta vinculada para entrar com outra.",L"Unlink this account to sign in with another.",L"Desvincula la cuenta para entrar con otra.");
 case 10:return withImage?TR(L"Retira a imagem da próxima pergunta.",L"Remove the image from your next question.",L"Quita la imagen de la próxima pregunta."):TR(L"Escolha um PNG ou JPG de até 3 MB no computador.",L"Choose a PNG or JPG up to 3 MB on your PC.",L"Elige un PNG o JPG de hasta 3 MB en tu PC.");
 case 11:return TR(L"Use Win + Shift + S para recortar a tela. Depois clique aqui.",L"Capture with Win + Shift + S, then click here.",L"Recorta con Win + Shift + S y pulsa aquí.");
 case 15:return TR(L"Troca o idioma dos menus e das próximas respostas.",L"Change menu language and future replies.",L"Cambia el idioma de menús y próximas respuestas.");
 case 19:return TR(L"Salva o acesso neste usuário do Windows. Evite em PC compartilhado.",L"Save sign-in for this Windows user. Avoid on shared PCs.",L"Guarda el acceso para este usuario de Windows. Evita PC compartidos.");
 case 20:return TR(L"Escolha qual modelo de IA responde à próxima pergunta.",L"Choose the AI model for your next question.",L"Elige el modelo de IA para tu próxima pregunta.");
 case 21:return TR(L"No jogo, digite /termina. Copie com Ctrl + C e cole aqui com Ctrl + V.",L"Type /termina in game. Copy with Ctrl + C and paste here with Ctrl + V.",L"Escribe /termina en el juego. Copia con Ctrl + C y pega con Ctrl + V.");
 case 23:return TR(L"Enter envia. Shift + Enter muda de linha. Ctrl + V cola texto ou imagem.",L"Enter sends. Shift + Enter adds a line. Ctrl + V pastes text or images.",L"Enter envía. Shift + Enter añade línea. Ctrl + V pega texto o imagen.");
 case 30:return TR(L"Ouro total da venda antes de taxas e despesas.",L"Total gold sold before fees and expenses.",L"Oro total de la venta antes de tasas y gastos.");
 case 31:return TR(L"Ouro gasto com materiais e outras despesas. Use 0 se não houver.",L"Gold spent on materials and expenses. Enter 0 if none.",L"Oro gastado en materiales y otros gastos. Usa 0 si no hay.");
 case 32:return TR(L"Porcentagem descontada da venda. Digite 5 para 5%.",L"Percentage deducted from sales. Enter 5 for 5%.",L"Porcentaje de la venta. Escribe 5 para un 5%.");
 case 33:return TR(L"Tempo total de coleta em minutos. Para uma hora, use 60.",L"Total farming time in minutes. Enter 60 for one hour.",L"Tiempo total en minutos. Usa 60 para una hora.");
 case 35:return TR(L"Abre a escolha de guia e o estilo das respostas.",L"Choose a guide and a teaching style.",L"Elige guía y estilo de respuesta.");
 case 36:return TR(L"Gerencie personagens, conversas salvas e memória após entrar.",L"Sign in to manage characters, saved chats and memory.",L"Inicia sesión para gestionar personajes, chats y memoria.");
 case 37:return TR(L"Mostra quanto cada modelo demorou para responder nesta sessão.",L"See how long each model took to reply in this session.",L"Compara tiempos de respuesta de esta sesión.");
 case 38:return temporary?TR(L"Fecha a conversa temporária e volta ao diário.",L"End the temporary chat and return to the journal.",L"Cierra el chat temporal y vuelve al diario."):TR(L"Inicia um chat sem histórico local. A pergunta ainda vai à OpenAI.",L"Start a chat without local history. OpenAI still receives the question.",L"Abre un chat sin historial local. OpenAI recibe la pregunta.");
 case 39:return TR(L"Controla o envio de notas e objetivos de outros chats. O histórico fica salvo.",L"Toggle sharing notes and previous goals. History remains saved.",L"Activa o pausa el envío de notas y metas. El historial se conserva.");
 case 41:case 42:return TR(L"Digite nome e reino e crie um perfil separado para este personagem.",L"Enter name and realm to create a separate profile.",L"Escribe nombre y reino para crear un perfil separado.");
 case 43:return TR(L"Escolha outro personagem salvo e retome suas conversas.",L"Select another saved character and resume their chats.",L"Elige otro personaje guardado y retoma sus chats.");
 case 45:return TR(L"Anote seus objetivos. Com memória ativa, o guia recebe essas notas.",L"Write your goals. Memory shares these notes with your guide.",L"Anota tus metas. La memoria activa las comparte con tu guía.");
 case 46:return TR(L"Grava o nome, os dados do personagem e as notas no perfil.",L"Save name, character details and notes to the profile.",L"Guarda nombre, datos del personaje y notas en el perfil.");
 case 48:case 49:return TR(L"Deixe vazio para listar ou digite uma palavra e clique em Conversas.",L"Leave blank to list all or type a keyword and click Chats.",L"Deja vacío o escribe una palabra y pulsa Conversaciones.");
 case 50:return TR(L"Digite o novo título no campo de busca e renomeie a conversa aberta.",L"Type a new title in the search field to rename the open chat.",L"Escribe el título en el buscador para renombrar el chat abierto.");
 case 51:return TR(L"Salva a conversa aberta em um arquivo de texto sem proteção.",L"Save the current chat as unencrypted text.",L"Guarda el chat abierto como texto sin cifrar.");
 case 52:return TR(L"Apaga a conversa aberta e o backup da conta. Ação permanente.",L"Permanently delete the open chat and the account backup.",L"Borra el chat abierto y la copia de la cuenta de forma permanente.");
 case 53:return TR(L"Apaga o perfil, seus chats e o backup da conta. Ação permanente.",L"Permanently delete this profile, its chats and the account backup.",L"Borra el perfil, sus chats y la copia de la cuenta para siempre.");
 case 54:return TR(L"Volta ao chat sem salvar as edições pendentes.",L"Return to chat without saving pending edits.",L"Vuelve al chat sin guardar cambios pendientes.");
 case 55:return TR(L"Cria ou substitui a cópia protegida do diário desta conta neste PC.",L"Create or replace the protected local backup of this account.",L"Crea o sustituye la copia protegida de esta cuenta en el PC.");
 case 56:return TR(L"Substitui todo o diário da conta pela última cópia local.",L"Replace the entire journal with the last local backup.",L"Reemplaza el diario completo por la última copia local.");
 case 58:case 59:case 60:case 61:return TR(L"Selecione o retrato para ver uma fala de exemplo. Confirme para usar.",L"Pick a portrait for a sample line. Confirm to use this guide.",L"Elige un retrato para ver un ejemplo. Confirma para usarlo.");
 case 62:return TR(L"Alterne entre guia, professor de classe, taverna e estrategista.",L"Cycle through guide, class teacher, tavern and strategist.",L"Alterna entre guía, maestro de clase, taberna y estratega.");
 case 63:return TR(L"Escolha entre passo a passo, resposta direta e explicação avançada.",L"Choose step by step, direct or advanced explanations.",L"Elige entre paso a paso, directo y avanzado.");
 case 64:return TR(L"Mostre reações, deixe o retrato parado ou esconda a imagem.",L"Show reactions, freeze the portrait or hide it.",L"Muestra reacciones, deja el retrato fijo u ocúltalo.");
 case 65:return TR(L"Ative ou desative sugestões de próximos passos.",L"Turn suggestions for next steps on or off.",L"Activa o desactiva sugerencias de próximos pasos.");
 case 66:return TR(L"Aplica o guia e suas escolhas e continua para a próxima tela.",L"Apply this guide and settings and continue.",L"Aplica la guía y tus opciones y continúa.");
 case 68:return TR(L"Confira os dados salvos e as notas que o guia pode usar.",L"Review saved details and notes your guide can use.",L"Revisa los datos y notas que puede usar tu guía.");
 case 69:return TR(L"Abre o guia rápido. Você também pode pressionar F1.",L"Open the quick guide or press F1.",L"Abre la guía rápida o pulsa F1.");
 default:return TR(L"Passe o mouse nos controles para ver como usar cada um.  F1 abre a ajuda.",L"Point to a control to learn what it does.  F1 opens help.",L"Pasa el ratón por los controles para ver su función.  F1 abre la ayuda.");
 }}
static int hintId=-1;
static void explain(int id){
 if(hintId!=id){hintId=id;SetWindowTextW(ui[70],hint(id));}
}
static void quickHelp(){
 MessageBoxW(window,TR(
 L"1. Escolha um guia e clique em Usar guia. Para trocar, clique no retrato do topo.\n\n2. Entre com ChatGPT. Autorize no navegador e volte para o Termina.\n\n3. Em Histórico, digite nome e reino e clique em Criar perfil. Para jogar sem salvar conversas neste PC, volte ao chat e use Temporário.\n\n4. Para personalizar a resposta, use /termina no jogo, copie o resumo e cole em Personagem.\n\n5. Escreva uma pergunta ou escolha um tema à esquerda. Enter envia e Shift + Enter muda de linha.\n\nWin + Shift + S captura a tela. Ctrl + V cola no campo da pergunta. Ctrl + Alt + T mostra ou oculta o Termina.",
 L"1. Choose a guide and click Use guide. Click the top portrait to change it.\n\n2. Sign in with ChatGPT in your browser and return here.\n\n3. In History enter name and realm and choose Create profile. For no local chat history, return to chat and select Private.\n\n4. For tailored advice copy the /termina summary from the game into Character.\n\n5. Type a question or choose a topic on the left. Enter sends and Shift + Enter starts a new line.\n\nWin + Shift + S captures the screen. Ctrl + V pastes in the question box. Ctrl + Alt + T shows or hides Termina.",
 L"1. Elige un guía y pulsa Usar guía. Pulsa el retrato superior para cambiar.\n\n2. Entra con ChatGPT en el navegador y vuelve aquí.\n\n3. En Historial escribe nombre y reino y pulsa Crear perfil. Para no guardar chats locales vuelve al chat y elige Temporal.\n\n4. Copia el resumen de /termina del juego en Personaje para personalizar las respuestas.\n\n5. Escribe una pregunta o elige un tema de la izquierda. Enter envía y Shift + Enter añade una línea.\n\nWin + Shift + S captura la pantalla. Ctrl + V pega en la pregunta. Ctrl + Alt + T muestra u oculta Termina."),TR(L"Como usar o WoW Termina",L"Using WoW Termina",L"Cómo usar WoW Termina"),64);
}
