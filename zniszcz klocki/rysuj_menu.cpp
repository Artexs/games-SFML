#include "rysuj_menu.h"

RysujMenu::RysujMenu(Dane* p_dane, sf::RenderWindow* p_okno)
	:dane(p_dane)
	,okno(p_okno)
	,m_plansza(p_dane, p_okno)
{
	font.loadFromFile("Hang-Tuah.ttf"); //arial.ttf

	uzupelnij_tekst_do_wyswietlenia();
	stworz_obiekty_text();
}

void RysujMenu::ekranPowitalny()
{
	rysuj_tlo_menu();
	sfml_text[18].setPosition(sf::Vector2f(220.0f, 100.0f));
	sfml_text[18].setCharacterSize(80);
	sfml_text[19].setPosition(sf::Vector2f(170.0f, 220.0f));
	sfml_text[19].setCharacterSize(23);

	//sfml_text[9].setPosition(sf::Vector2f(200.0f, 150.0f));
	//sfml_text[10].setPosition(sf::Vector2f(170.0f, 190.0f));
	//sfml_text[11].setPosition(sf::Vector2f(270.0f, 190.0f));
	//sfml_text[12].setPosition(sf::Vector2f(370.0f, 190.0f));
	//(*okno).draw(sfml_text[10]);
	//(*okno).draw(sfml_text[11]);
	//(*okno).draw(sfml_text[12]);
	(*okno).draw(sfml_text[18]);
	(*okno).draw(sfml_text[19]);
}

void RysujMenu::pauseMenu()
{
	rysuj_tlo_menu();

	int max_lvl = 0;
	while (dane->dostepne_poziomy[max_lvl] == true)
		max_lvl++;
	std::string temp = "Zmien level cyfry 1-" + std::to_string(max_lvl);
	tresc_tekstu[12] = temp;
	sfml_text[12].setString(tresc_tekstu[12]);

	sfml_text[8].setPosition(sf::Vector2f(280.0f, 105.0f));
	sfml_text[8].setCharacterSize(27);

	sfml_text[12].setPosition(sf::Vector2f(210.0f, 150.0f));
	sfml_text[13].setPosition(sf::Vector2f(265.0f, 180.0f));
	sfml_text[14].setPosition(sf::Vector2f(265.0f, 210.0f));
	sfml_text[15].setPosition(sf::Vector2f(240.0f, 350.0f));
	sfml_text[20].setPosition(sf::Vector2f(200.0f, 260.0f));

	for (int i = 12; i <= 15; i++)
		(*okno).draw(sfml_text[i]);
	okno->draw(sfml_text[8]);
	okno->draw(sfml_text[20]);
}
void RysujMenu::restart()
{
	rysuj_tlo_menu();
	sfml_text[16].setPosition(sf::Vector2f(190.0f, 110.0f));
	okno->draw(sfml_text[16]);
}
void RysujMenu::nowyPoziom()
{
	std::string temp ="";
	if (dane->dostepne_poziomy[dane->nastepny_level-1])
	{
		temp = "Rozpocznij poziom ";
		temp += std::to_string(dane->nastepny_level);
		temp += "? \n\nEnter - tak        Esc - wroc";
	}
	else
	{
		temp = "Poziom ";
		temp += std::to_string(dane->nastepny_level);
		temp += " niedostêpny \n\n                       Esc - wroc";
	}
	tresc_tekstu[10] = temp;
	sfml_text[10].setString(tresc_tekstu[10]);


	rysuj_tlo_menu();
	sfml_text[10].setPosition(sf::Vector2f(190.0f, 110.0f));
	okno->draw(sfml_text[10]);
}
void RysujMenu::wyjscieMenu()
{
	rysuj_tlo_menu();
	sfml_text[17].setPosition(sf::Vector2f(210.0f, 110.0f));
	(*okno).draw(sfml_text[17]);
}
void RysujMenu::plansza()
{
	m_plansza.rysuj();
	graUI();
}
void RysujMenu::graUI()
{
	std::string temp = "Poziom " + std::to_string(dane->aktualny_level);
	tresc_tekstu[1] = temp;
	sfml_text[1].setString(tresc_tekstu[1]);

	sfml_text[0].setPosition(sf::Vector2f(50.0f, 350.0f));
	sfml_text[1].setPosition(sf::Vector2f(20.0f, 20.0f));
	sfml_text[0].setCharacterSize(28);
	sfml_text[1].setCharacterSize(15);
	if(!dane->pusc_pilke_rozpocznij_gre)
		okno->draw(sfml_text[0]);
	okno->draw(sfml_text[1]);
//	sfml_text[2].setPosition(sf::Vector2f(250.0f, 60.0f));
//	sfml_text[3].setPosition(sf::Vector2f(250.0f, 80.0f));
//	sfml_text[4].setPosition(sf::Vector2f(250.0f, 100.0f));
//	sfml_text[5].setPosition(sf::Vector2f(250.0f, 120.0f));
//	sfml_text[6].setPosition(sf::Vector2f(250.0f, 140.0f));
//	sfml_text[7].setPosition(sf::Vector2f(320.0f, 180.0f));
//	sfml_text[7].setCharacterSize(23);
//	//for (int i = 0; i < 8; i++)
//		//(*okno).draw(sfml_text[i]);
}
void RysujMenu::przegrales()
{
	rysuj_tlo_menu();
	sfml_text[11].setPosition(sf::Vector2f(210.0f, 110.0f));
	okno->draw(sfml_text[11]);
}

void RysujMenu::wygrana()
{
	rysuj_tlo_menu();
	sfml_text[9].setCharacterSize(60);
	sfml_text[9].setPosition(sf::Vector2f(175.0f, 110.0f));
	sfml_text[10].setPosition(sf::Vector2f(220.0f, 220.0f));
	okno->draw(sfml_text[9]);
	okno->draw(sfml_text[10]);
}

void RysujMenu::uzupelnij_tekst_do_wyswietlenia()
{
	std::string temp;
	temp = "Wcisnij strzalke w DOL aby puscic pilke";	
	tresc_tekstu.push_back(temp);// 0
	temp = "Poziom";
	tresc_tekstu.push_back(temp);// 1
	//temp = "Strzalka w lewo - przesun klocek w lewo";
	tresc_tekstu.push_back(temp);// 2
	//temp = "Strzalka w prawo - przesun klocek w prawo";
	tresc_tekstu.push_back(temp);// 3
	//temp = "Strzalka w gore - obroc klocek";
	tresc_tekstu.push_back(temp);// 4
	//temp = "Strzalka w dol - przyspiesz opadanie klocka";
	tresc_tekstu.push_back(temp);// 5
	//temp = "Spacja - postaw klocek na sam dol";
	tresc_tekstu.push_back(temp);// 6
	//temp = "Ilosc punktow:   0";
	tresc_tekstu.push_back(temp);// 7
	temp = "Pauza";
	tresc_tekstu.push_back(temp);// 8
	temp = "WYGRALES!";
	tresc_tekstu.push_back(temp);// 9
	temp = "ENTER nastepny poziom\n\n   ESC powrot do menu";
	tresc_tekstu.push_back(temp);// 10
	temp = "Przegrales\n\nENTER - restart \n\nESC - powrot do menu ";
	tresc_tekstu.push_back(temp);// 11
	temp = "Zmien level cyfry 1-8";
	tresc_tekstu.push_back(temp);// 12
	temp = "R - restart";
	tresc_tekstu.push_back(temp);// 13
	temp = "W - wyjscie";
	tresc_tekstu.push_back(temp);// 14
	temp = "ESC - wroc do gry";
	tresc_tekstu.push_back(temp);// 15
	temp = "Czy chcesz zaczac od nowa?\n\nEnter - tak               Esc - nie";
	tresc_tekstu.push_back(temp);// 16
	temp = "Czy chcesz wyjsc z gry?\n\nW - tak          Esc - nie";
	tresc_tekstu.push_back(temp);// 17
	temp = "Zbijak";
	tresc_tekstu.push_back(temp);// 18
	temp = "Wcisnij ENTER aby zaczac\n\n \t\t  Sterowanie:\n   Strzalki (PRAWO, LEWO)\n \t\t  ESC - pauza";
	tresc_tekstu.push_back(temp);// 19
	temp = "\t\t\tSterowanie:\n\n   Strzalki (PRAWO, LEWO)";
	tresc_tekstu.push_back(temp);// 20
}
void RysujMenu::stworz_obiekty_text()
{
	int size = tresc_tekstu.size();
	for (int i = 0; i < size; i++)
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
void RysujMenu::rysuj_tlo_menu()
{
	sf::RectangleShape tlo(sf::Vector2f(300, 300));
	tlo.setPosition(sf::Vector2f(165, 85));
	tlo.setFillColor(sf::Color(120, 120, 120));
	tlo.setOutlineThickness(5);
	tlo.setOutlineColor(sf::Color::Green);//(250, 150, 100));
	okno->draw(tlo);
}