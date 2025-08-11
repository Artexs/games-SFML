#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>

class Rysuj_UI
{
public:
	Rysuj_UI(sf::RenderWindow* wczytaj_okno);
	void zaktualizuj_liczbe_pkt(int punkty);
	void rysuj_UI_tetris();

	void menu();
	void menu_restart();
	void menu_wyjscie();
	void ekran_powitalny();

private:
	void uzupelnij_tekst_do_wyswietlenia();
	void stworz_obiekty_text();
	void rysuj_tlo_menu();


	std::vector<std::string> tresc_tekstu;
	std::vector<sf::Text> sfml_text;
	sf::Font font;
	sf::RenderWindow* okno;
};