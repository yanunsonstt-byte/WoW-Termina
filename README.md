# WoW Termina 0.4.1

Windows 10/11 x64 · Alpha · Português / English / Español
 
[Download / Baixar / Descargar](https://github.com/yanunsonstt-byte/WoW-Termina/releases) · [Builds](https://github.com/yanunsonstt-byte/WoW-Termina/actions/workflows/release.yml)

## Português

Assistente externo para WoW Forever com um addon opcional de perfil. Em Releases, baixe WoW-Termina-0.4.1.zip para obter os dois. Feche a versão antiga, extraia e abra WoW-Termina-0.4.1.exe. Não precisa de Python. Autorize o ChatGPT pelo navegador. Para mudar o idioma do aplicativo e das próximas respostas, clique no idioma ao lado de Enviar. O Windows mantém a escolha.

1. Com o jogo fechado, copie a pasta WoWTermina para Interface/AddOns do cliente. Confira se o arquivo WoWTermina.toc fica diretamente dentro de WoWTermina.
2. Fora de combate, digite /termina e use Ctrl+C. Cole em Personagem. Confira nível, zona, reino, saldo e profissões. Complete dados ausentes à mão.
3. Use Win + Shift + S para recortar a área do jogo. No campo de pergunta, pressione Ctrl + V ou use Colar print. Um PNG ou JPEG de até 3 MiB por vez. Se a imagem for grande, recorte uma área menor. Confira o recorte antes de confirmar. Remover descarta o anexo.
4. Exemplo de pergunta — Vale a pena matar este mob no meu nível? Compare XP, risco e valor do saque. Se tiver só preço de vendedor, separe do preço de leilão.
5. Clique no campo de texto e use Win + H para ditar pelo Windows. Revise antes de enviar. O Termina não grava áudio. Enter envia, Shift + Enter quebra a linha e Ctrl + Alt + T mostra ou oculta o app se o atalho estiver livre.

A pesquisa é solicitada em todas as perguntas. O modelo precisa aceitar busca e, para prints, imagens com busca. Em caso de recusa, troque de modelo. Confira as fontes. Não há cotação ao vivo da Casa de Leilões. Para comparar um lote, informe preço e quantidade ou cole um print. A calculadora usa (venda × (1 − taxa/100) − custos) × 60/minutos para calcular gold por hora.

Privacidade e uso — A OpenAI recebe pergunta, perfil informado, anexo confirmado e até quatro trocas anteriores em texto. Pesquisas podem envolver serviços externos. O ditado segue as configurações da Microsoft. Lembrar login usa a proteção DPAPI do usuário Windows. Idioma, vínculo e modelo podem ficar no registro mesmo após sair. Não compartilhe tokens, códigos ou links de retorno. O app não exige chave da API. Confira limites e créditos adicionais em Uso antes de começar. O programa não verifica o saldo do plano. Não controla o jogo.

## English

Download WoW-Termina-0.4.1.zip from Releases, close the previous version, extract and run the EXE. No Python required. Sign in with ChatGPT in your browser. Select English next to Send. For the optional addon, copy WoWTermina into Interface/AddOns with the game closed. Type /termina out of combat, copy with Ctrl+C and paste into Character. The addon follows the game language.

Capture with Win + Shift + S, paste in the question box with Ctrl + V, ask whether the mob is worth farming at your level and confirm the image. One PNG or JPEG up to 3 MiB. Win + H uses Windows voice typing. Enter sends, Shift + Enter inserts a line break and Ctrl + Alt + T toggles the window.

Every question requests web search. Model support varies. Check sources and realm prices. There is no live auction feed. OpenAI receives the question, profile, confirmed attachment and up to four previous text exchanges. Search may involve third parties. Windows protects optional saved sessions with DPAPI. Check Usage for limits and extra credits. Never share sign-in links or credentials.

## Español

Descarga WoW-Termina-0.4.1.zip desde Releases, cierra la versión anterior, extrae el archivo y ejecuta el EXE. No requiere Python. Inicia sesión con ChatGPT en el navegador. Elige Español junto a Enviar. Para el addon opcional, copia WoWTermina en Interface/AddOns con el juego cerrado. Fuera de combate escribe /termina, copia con Ctrl+C y pega en Personaje. El addon sigue el idioma del juego.

Recorta con Win + Shift + S, pega con Ctrl + V en la pregunta, consulta si te conviene matar a esa criatura a tu nivel y confirma la imagen. Un PNG o JPEG de hasta 3 MiB. Win + H activa el dictado de Windows. Enter envía, Shift + Enter inserta una línea y Ctrl + Alt + T muestra u oculta la ventana.

Cada pregunta solicita búsqueda web. La compatibilidad depende del modelo. Comprueba fuentes y precios del reino. No hay acceso en vivo a las subastas. OpenAI recibe tu pregunta, perfil, adjunto confirmado y hasta cuatro intercambios previos de texto. La búsqueda puede usar terceros. Windows protege la sesión guardada opcional con DPAPI. Revisa límites y créditos adicionales en Uso. Nunca compartas enlaces de acceso ni credenciales.

## Development

Linux x86-64 build environment with GCC, Python 3, libLLVM.so.19.1 and GNU ld with i386pep support. Run bash build.sh in the source root to produce WoW-Termina.exe. Run bash test.sh with texlua installed. Artwork is prebuilt. Optional art.sh requires Inkscape and ImageMagick.

The test suite uses simulated sessions and service responses, clipboard format checks and Lua UI mocks. Before publishing, test on Windows with a real sign-in, text search, clipboard capture, dictation, language persistence, hotkey, logout and /termina in the client. Unsigned experimental build. Independent project.

### Publishing

Update the app and addon version markers, NOTES.md and VERSION together on main. A push changing VERSION runs the tests and build in Debian 13 and publishes a GitHub pre-release with an EXE, ZIP and SHA256SUMS.txt. Only the publish job can write release assets. To retry a failed build before publication, use Actions → Termina Release → Run workflow on main. Existing releases are not overwritten.
