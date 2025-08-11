#pragma once
#include <SFML/Graphics.hpp>
#include "dane.h"
#include "rysuj_plansze.h"
#include "LOG.h"
class RysujMenu
{
public:
	RysujMenu(Dane*, sf::RenderWindow*);
	void ekranPowitalny();
	void pauseMenu();
	void restart();
	void nowyPoziom();
	void wyjscieMenu();
	void plansza();
	void graUI();
	void przegrales();
	void wygrana();
private:
	void uzupelnij_tekst_do_wyswietlenia();
	void stworz_obiekty_text();
	void rysuj_tlo_menu();

	std::vector<std::string> tresc_tekstu;
	std::vector<sf::Text> sfml_text;
	sf::Font font;
	Dane* dane;
	sf::RenderWindow* okno;
	RysujPlansze m_plansza;
};

