#pragma once
#include <SFML/Graphics.hpp>
#include "fizyka.h"
#include "dane.h"
#include "rysuj_menu.h"
#include "event_handler.h"
#include <iostream>
// render operuje na odwroconym ukl wspolrzednych (y skierowane w dol)
// pkt (0,0) planszy jest przesuniety o offset (PLANSZA_OFFSET, PLANSZA_OFFSET)

class Engine
{
public:
	Engine();
	void render_klatki();
	bool okno_otwarte();

private:
	void rysujKlatke();

	Dane dane;
	sf::RenderWindow okno;

	Fizyka fizyka;
	RysujMenu rysuj_menu;
	EventHandler event_handler;
};


