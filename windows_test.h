// Separate CI binary. Uses an isolated test database, no ChatGPT account.
static U probe(){
 if(!initJournal(L"probe.sqlite"))return 11;
 COPY(hero.name,L"Test realm");COPY(hero.info,L"Nível=32");hero.guide=3;
 if(!saveHero())return 12;
 COPY(turn.q,L"Subi quatro níveis");COPY(turn.a,L"36");turn.guide=3;
 if(!writeTurn(0))return 13;
 int id=who;
 closeJournal();
 if(!initJournal(L"probe.sqlite")||!loadHero(id)||hero.guide!=3||!eq(hero.info,L"Nível=32"))return 14;
 thread=latest();if(!thread||!deleteDiary(1))return 15;
 closeJournal();DeleteFileW(L"probe.sqlite");return 0;
}
