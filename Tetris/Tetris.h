#pragma once
#include "Dane.h"
#include "Obsluga_planszy.h"
#include "Obsluga_klocka.h"
#include "Rysuj_plansze.h"
#include <algorithm>

struct Config
{
	int i=0;
	int ilosc_pkt=0;
	int szybkosc_gry=1200;
	int modyfikator_szybkosci_gry=1;
};

class Tetris
{
public:
	Tetris(sf::RenderWindow* okno);
	void frame();
	void nowa_gra(int poziom_trudnosci);
	int punkty();
	Obsluga_klocka* get_klocek();

private:
	void zaktualizuj_pkt(int usuniete_wiersze);

	Config config;
	Dane dane;
	Obsluga_planszy plansza;
	Obsluga_klocka klocek;
	Rysuj_plansze plansza_UI;
};

