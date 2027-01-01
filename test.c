#define SIM
#include "main.c"
#include "clipboard.h"
#include "update.h"
#include <assert.h>
#include <stdio.h>
int main(){
 assert(versionCode(L"1.10.0")>versionCode(L"1.9.99"));
 assert(versionCode(L"1.0.0/../")<0&&versionCode(L"01.0.0")<0);
 #define EXAMPLE L"{\"draft\":false,\"tag_name\":\"v90000.1.0\",\"body\":\"Changes\",\"assets\":[{\"name\":\"WoW-Termina-Setup-90000.1.0.exe\",\"state\":\"uploaded\",\"size\":2500000,\"digest\":\"sha256:0000000000000000000000000000000000000000000000000000000000000000\"}]}"
 assert(selectRelease(L"[{\"draft\":true,\"tag_name\":\"v9.9.9\"}," EXAMPLE L"]"));
 assert(eq(offer.path,L"/yanunsonstt-byte/WoW-Termina/releases/download/v90000.1.0/WoW-Termina-Setup-90000.1.0.exe"));
 unsigned char bytes[32]={0};assert(hashOK(bytes,offer.hash));bytes[0]=1;assert(!hashOK(bytes,offer.hash));
 assert(!selectRelease(L"[{\"draft\":false,\"tag_name\":\"v0.0.1\"}]")&&!selectRelease(L"[]"));
 assert(!selectRelease(L"[{\"draft\":false,\"tag_name\":\"v9.9.9\",\"assets\":[]}]"));
 unsigned char png[24]={137,80,78,71,13,10,26,10,0,0,0,0,73,69,78,68};assert(pngLength(png,24)==20&&!pngLength(png,19));png[8]=255;assert(!pngLength(png,24));
 assert(keepSession(1,429)&&keepSession(1,503)&&keepSession(1,0));
 assert(!keepSession(1,401)&&!keepSession(0,200));
 add(json,L"{\"models\":[]}");assert(catalog()==0);json[0]=0;
 
 add(json,L"{\"a\":[1,{},[3,4]],\"models\":[{\"slug\":\"unavailable\",\"visibility\":\"hide\"},{\"slug\":\"model-test\",\"visibility\":\"list\",\"display_name\":\"Test\"}]}");
 assert(catalog()==1&&eq(names[0],L"Test"));
 json[0]=0;add(json,L"event: response.output_text.delta\r\ndata: {\"type\":\"response.output_text.delta\",\"delta\":\"Ol\\u00e1\"}\r\n\r\n");
 assert(!events());assert(eq(answer,L"Olá"));json[0]=0;add(json,L"data: {\"type\":\"response.output_text.delta\",\"delta\":\"Olá\"}\n");add(json,L"data: {\"type\":\"response.completed\"}\n");assert(events()&&eq(answer,L"Olá"));
 assert(hasScope(L"openid chatgpt.tokens.use.direct profile",L"chatgpt.tokens.use.direct"));
 assert(!hasScope(L"openid chatgpt.tokens.use.direct1",L"chatgpt.tokens.use.direct"));
 assert(!matches(L"{\"x\":{\"iss\":\"a\"},\"iss\":\"b\"}",L"iss",L"a"));
 W field[64];assert(param("state=abc&code=x%2By%3D HTTP/1.1","code",field,64)&&eq(field,L"x+y="));
 assert(!param("code=bad%00 HTTP/1.1","code",field,64));
 assert(!param("other=abc HTTP/1.1","state",field,64));
 add(profile,L"Couraria 125");add(question,L"Farm de \"gold\"?");
 for(int i=0;i<6;i++) remember();
 assert(count==8);payload();for(int i=0;body[i];i++)putchar(body[i]<128?body[i]:'?');
 putchar(10);
 U hdr[10]={40,2,2,0x200001};assert(bitmapSize(hdr,56)&&!bitmapSize(hdr,55));hdr[4]=1;assert(!bitmapSize(hdr,56));lang=1;withImage=1;add(img64,L"YWJj");payload();
 for(int i=0;body[i];i++)putchar(body[i]<128?body[i]:'?');
 json[0]=0;
 add(json,L"data: {\"type\":\"response.completed\",\"response\":{\"output\":[{\"content\":[{\"type\":\"output_text\",\"text\":\"OK\",\"annotations\":[{\"type\":\"url_citation\",\"url\":\"https://foreverdb.net/example\"}]}]}]}}\n");
 assert(events()&&eq(answer,L"OK")&&linkCount==1);
 assert(number(L"10,5")==1050);
 add(hero.memo,L"private-note-test");add(previousGoal,L"other-topic-test");
 hero.guide=3;lang=2;payload();assert(locate(body,L"Vesper Graves")&&locate(body,L"private-note-test")&&locate(body,L"other-topic-test"));
 temporary=1;payload();assert(!locate(body,L"private-note-test")&&!locate(body,L"other-topic-test"));
 temporary=0;hero.noMemo=1;payload();assert(!locate(body,L"private-note-test")&&!locate(body,L"other-topic-test")); assert(proposed(L"Estou matando um mob nível 48",L"Nível=29")==0);
 assert(proposed(L"Estou no nível 75 de mineração",L"Nível=29")==0);
 assert(proposed(L"Estou no nível 31",L"Nível=29")==31);
 assert(proposed(L"I gained 4 levels",L"Level=29")==33);
 assert(proposed(L"Soy nivel 35",L"Nivel=29")==35);
 assert(sourceKind(L"https://news.blizzard.com/en-us/article/1")==1);
 assert(sourceKind(L"https://news.blizzard.com.fake.test/")==5);
 assert(sourceKind(L"https://foreverdb.net@other.test/")==0);
 assert(sourceKind(L"https://forevermeta.gg/classes")==3);
 assert(sourceKind(L"https://www.wowhead.com/classic/item=1")==5);
 assert(sourceKind(L"https://www.wowhead.com/forever/item=1")==4);
 assert(sourceKind(L"http://foreverdb.net/")==0);
 json[0]=0;
 add(json,L"data: {\"type\":\"response.output_text.annotation.added\",\"annotation\":{\"type\":\"url_citation\",\"url\":\"https://foreverdb.net/example\"}}\n");
 add(json,L"data: {\"type\":\"response.completed\",\"response\":{\"output\":[{\"content\":[{\"type\":\"output_text\",\"text\":\"OK\",\"annotations\":[{\"type\":\"url_citation\",\"url\":\"https://foreverdb.net/example\"}]}]}]}}\n");
 assert(events()&&linkCount==1);
 W refs[200];sourceList(refs,200);assert(locate(refs,L"ForeverDB"));
 linkCount=0;lang=0;sourceList(refs,200);assert(locate(refs,L"Sem fonte citada"));
 count=0;profile[0]=0;add(profile,L"WoW Forever | Nome=HiddenActor | Nível=32 | Zona=Vale Gris | Mão principal=Espada");
 for(int i=0;i<4;i++)for(lang=0;lang<3;lang++)for(int j=0;j<3;j++){
 hero.guide=i;hero.depth=j;payload();
 assert(locate(body,guides[i])&&locate(body,L"precisão vem antes")&&locate(body,L"não repita passos"));
 assert(!locate(body,L"HiddenActor")&&locate(body,L"Espada")&&locate(body,L"Vale Gris"));
 assert(locate(body,L"ForeverDB")&&locate(body,L"não crie urls"));
 }
return 0;
}
