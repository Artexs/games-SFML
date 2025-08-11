#pragma once
#include <SFML/Graphics.hpp>
#include "Dane.h"


class Rysuj_plansze
{
public:
	Rysuj_plansze(sf::RenderWindow* wczytaj_okno, Dane* wczytaj_dane);
	void rysuj();
	void dodatkowy_klocek(bool wlaczyc);
private:
	void wyglad_klockow_init (sf::RectangleShape* klocek, const int liczba_klockow);
	void rysuj_plansze();
	void rysuj_klocek();
	void rysuj_pomocniczy_klocek();

	bool pomocniczy_klocek;
	sf::RenderWindow* okno;
	sf::RectangleShape klocek[8];  //0-pusty klocek, 1-7 klocki
	Dane* dane;
};
