#pragma once
#include <SFML/Graphics.hpp>
#include "Rysuj_UI.h"
#include "Tetris.h"
#include "Obsluga_klocka.h"

//#include <iostream>
//#include "Dane.h"
//#include "Rysuj_plansze.h"

//dodac klase zawierajaca dane konfiguracyjne w jednym miejscu

class GUI
{
public:
	GUI();
	void render_klatki();
	bool czy_okno_otwarte();

private:
    void event_handler();
	void rysuj_klatke();

	int sterowanie;
	sf::RenderWindow okno;
	Rysuj_UI UI;
	Tetris tetris;
	Obsluga_klocka* klocek;
};
