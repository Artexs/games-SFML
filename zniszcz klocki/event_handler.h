#pragma once
#include <SFML/Graphics.hpp>
#include "fizyka.h"
#include "dane.h"
class EventHandler
{
public:
	EventHandler(Dane*, sf::RenderWindow*, Fizyka*);
	void Input();
private:
	void global();
	void ekranPowitalny();
	void gra();
	void pauza();
	void nowyPoziom();
	void restart();
	void wyjscie();
	void przegrales();
	void wygrales();

	bool keyPressed(sf::Keyboard::Key);
	void przygotujNastepnyLevel(sf::Keyboard::Key, int);

	typedef sf::Keyboard key;
	Dane* dane;
	sf::RenderWindow* okno;
	Fizyka* fizyka;
	sf::Event event;
};

