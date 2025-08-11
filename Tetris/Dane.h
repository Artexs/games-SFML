#pragma once

struct pojedynczy_klocek
{
	int x[4] ;
	int y[4];
	int rodzaj_klocka;
	//bool klocek_aktywny = false;
};

class Dane
{
public:
	const int MAXY = 20;
	const int MAXX = 10;
	pojedynczy_klocek aktualny_klocek;
	pojedynczy_klocek nastepny_klocek;
	int plansza[10][21];	//0 - pusta plansza, <1,7> - numery klockow
};