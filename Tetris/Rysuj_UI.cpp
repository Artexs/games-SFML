#include "Rysuj_UI.h"
//public

Rysuj_UI::Rysuj_UI(sf::RenderWindow* wczytaj_okno)
	:okno(wczytaj_okno)
{
	font.loadFromFile("Hang-Tuah.ttf"); //arial.ttf

	uzupelnij_tekst_do_wyswietlenia();
	stworz_obiekty_text();
}
void Rysuj_UI::zaktualizuj_liczbe_pkt(int punkty)
{
	tresc_tekstu[7] = "Ilosc punktow:   " + std::to_string(punkty);
	sfml_text[7].setString(tresc_tekstu[7]);
}
void Rysuj_UI::rysuj_UI_tetris()
{
	sfml_text[0].setPosition(sf::Vector2f(360.0f, 11.0f));
	sfml_text[0].setCharacterSize(23);
	sfml_text[1].setPosition(sf::Vector2f(250.0f, 40.0f));
	sfml_text[2].setPosition(sf::Vector2f(250.0f, 60.0f));
	sfml_text[3].setPosition(sf::Vector2f(250.0f, 80.0f));
	sfml_text[4].setPosition(sf::Vector2f(250.0f, 100.0f));
	sfml_text[5].setPosition(sf::Vector2f(250.0f, 120.0f));
	sfml_text[6].setPosition(sf::Vector2f(250.0f, 140.0f));
	sfml_text[7].setPosition(sf::Vector2f(320.0f, 180.0f));
	sfml_text[7].setCharacterSize(23);
	for (int i = 0; i < 8; i++)
		(*okno).draw(sfml_text[i]);
}

void Rysuj_UI::menu()
{
	rysuj_tlo_menu();
	sfml_text[8].setPosition(sf::Vector2f(280.0f, 105.0f));
	sfml_text[8].setCharacterSize(27);

	//sfml_text[9].setPosition(sf::Vector2f(200.0f, 150.0f));
	//sfml_text[10].setPosition(sf::Vector2f(170.0f, 170.0f));
	//sfml_text[11].setPosition(sf::Vector2f(270.0f, 170.0f));
	//sfml_text[12].setPosition(sf::Vector2f(370.0f, 170.0f));

	sfml_text[13].setPosition(sf::Vector2f(265.0f, 180.0f));
	sfml_text[14].setPosition(sf::Vector2f(265.0f, 210.0f));

	sfml_text[15].setPosition(sf::Vector2f(240.0f, 350.0f));
	for (int i = 13; i <= 15; i++)
		(*okno).draw(sfml_text[i]);
		(*okno).draw(sfml_text[8]);
}
void Rysuj_UI::menu_restart()
{
	rysuj_tlo_menu();
	sfml_text[16].setPosition(sf::Vector2f(190.0f, 110.0f));
	(*okno).draw(sfml_text[16]);
}
void Rysuj_UI::menu_wyjscie()
{
	rysuj_tlo_menu();
	sfml_text[17].setPosition(sf::Vector2f(210.0f, 110.0f));
	(*okno).draw(sfml_text[17]);
}
void Rysuj_UI::ekran_powitalny()
{
	rysuj_tlo_menu();
	sfml_text[18].setPosition(sf::Vector2f(250.0f, 100.0f));
	sfml_text[18].setCharacterSize(50);
	sfml_text[19].setPosition(sf::Vector2f(200.0f, 170.0f));

	//sfml_text[9].setPosition(sf::Vector2f(200.0f, 150.0f));
	sfml_text[10].setPosition(sf::Vector2f(170.0f, 190.0f));
	sfml_text[11].setPosition(sf::Vector2f(270.0f, 190.0f));
	sfml_text[12].setPosition(sf::Vector2f(370.0f, 190.0f));
	(*okno).draw(sfml_text[10]);
	(*okno).draw(sfml_text[11]);
	(*okno).draw(sfml_text[12]);
	(*okno).draw(sfml_text[18]);
	(*okno).draw(sfml_text[19]);
}

//private
void Rysuj_UI::uzupelnij_tekst_do_wyswietlenia()
{
	std::string temp;
	temp = "Sterowanie:";			  // 0	
	tresc_tekstu.push_back(temp);// 0
	temp = "P - pauza";
	tresc_tekstu.push_back(temp);// 1
	temp = "Strzalka w lewo - przesun klocek w lewo";
	tresc_tekstu.push_back(temp);// 2
	temp = "Strzalka w prawo - przesun klocek w prawo";
	tresc_tekstu.push_back(temp);// 3
	temp = "Strzalka w gore - obroc klocek";
	tresc_tekstu.push_back(temp);// 4
	temp = "Strzalka w dol - przyspiesz opadanie klocka";
	tresc_tekstu.push_back(temp);// 5
	temp = "Spacja - postaw klocek na sam dol";
	tresc_tekstu.push_back(temp);// 6
	temp = "Ilosc punktow:   0";
	tresc_tekstu.push_back(temp);// 7
	temp = "Pauza";
	tresc_tekstu.push_back(temp);// 8
	temp = "Wybierz poziom trudnosci:";
	tresc_tekstu.push_back(temp);// 9
	temp = "1 - latwy";
	tresc_tekstu.push_back(temp);// 10
	temp = "2 - sredni";
	tresc_tekstu.push_back(temp);// 11
	temp = "3 - trudny";
	tresc_tekstu.push_back(temp);// 12
	temp = "R - restart";
	tresc_tekstu.push_back(temp);// 13
	temp = "W - wyjscie";
	tresc_tekstu.push_back(temp);// 14
	temp = "P - wroc do gry";
	tresc_tekstu.push_back(temp);// 15
	temp = "Czy chcesz zaczac od nowa?\n\nEnter - tak            Esc - nie";
	tresc_tekstu.push_back(temp);// 16
	temp = "Czy chcesz wyjsc z gry?\n\nEnter - tak      Esc - nie";
	tresc_tekstu.push_back(temp);// 17
	temp = "Tetris";
	tresc_tekstu.push_back(temp);// 18
	temp = "Wybierz poziom trudnosci";
	tresc_tekstu.push_back(temp);// 19
}
void Rysuj_UI::stworz_obiekty_text()
{
	for (int i = 0; i < tresc_tekstu.size(); i++)
	{
		sf::Text text;
		text.setFont(font);
		text.setString(tresc_tekstu[i]);
		text.setCharacterSize(17);
		text.setFillColor(sf::Color::Green);
		text.setStyle(sf::Text::Bold);// | sf::Text::Underlined);
		sfml_text.push_back(text);
	}
}
void Rysuj_UI::rysuj_tlo_menu()
{
	sf::RectangleShape tlo(sf::Vector2f(300, 300));
	tlo.setPosition(sf::Vector2f(165, 85));
	tlo.setFillColor(sf::Color(120, 120, 120));
	tlo.setOutlineThickness(5);
	tlo.setOutlineColor(sf::Color::Green);//(250, 150, 100));
	(*okno).draw(tlo);
}