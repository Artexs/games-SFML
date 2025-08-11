#pragma once
#include "dane.h"
#include <SFML/Graphics.hpp>
#include <math.h>

class RysujPlansze
{
public:
	RysujPlansze(Dane*, sf::RenderWindow*);
	void rysuj();
private:
	void rysujPlansze();
	void rysujKlocki();
	void rysujPilki();
	void rysujPaletke();
	void rysujBonusy();
	void rysujNiesmiertelnosc();

	void init();
	Dane* dane;
	sf::RenderWindow* okno;
	sf::RectangleShape plansza;
	sf::RectangleShape klocek[14];  // rodzaje klockow
	sf::RectangleShape bonus[6];  // rodzaje klockow
	sf::CircleShape pilka;
	sf::RectangleShape paletka;
	sf::RectangleShape niesmiertelnosc;

};