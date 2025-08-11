#include "Tetris.h"

//public
Tetris::Tetris(sf::RenderWindow* okno)
	:plansza(&dane),
	klocek(&dane),
	plansza_UI(okno, &dane)
{
}
void Tetris::frame()
{
	int usuniete_wiersze = plansza.znajdz_usun_pelne_wiersze();
	zaktualizuj_pkt(usuniete_wiersze);

	if (config.i >= config.szybkosc_gry && !plansza.przegrales())
	{
		if (!klocek.dol())
		{
		    plansza.zapisz_klocek();
		    klocek.nowy_klocek();
		}
		config.szybkosc_gry -= config.modyfikator_szybkosci_gry;
		config.i = 0;
	}
	config.i += config.szybkosc_gry/60;
	plansza_UI.rysuj();
}
void Tetris::nowa_gra(int poziom_trudnosci)
{
	klocek.nowy_klocek();
	plansza.czysc_plansze();
	Config temp;
	config = temp;

	switch (poziom_trudnosci)
	{
	case 1:
		//grawitacja + dodatkowy klocek
		plansza.wlacz_tryb(true);
		plansza_UI.dodatkowy_klocek(true);
		config.modyfikator_szybkosci_gry = 1;
		//config.modyfikator_szybkosci_gry = (config.modyfikator_szybkosci_gry < 5) ? config.modyfikator_szybkosci_gry : 5;
		break;
	case 2:
		//dodatkowy klocek
		plansza.wlacz_tryb(false);
		plansza_UI.dodatkowy_klocek(true);
		config.modyfikator_szybkosci_gry = 3;
		//config.modyfikator_szybkosci_gry = (config.modyfikator_szybkosci_gry < 10) ? config.modyfikator_szybkosci_gry : 10;
		break;
	case 3:
		plansza.wlacz_tryb(false);
		plansza_UI.dodatkowy_klocek(false);
		config.modyfikator_szybkosci_gry = 5;
		//config.modyfikator_szybkosci_gry = (config.modyfikator_szybkosci_gry < 15) ? config.modyfikator_szybkosci_gry : 15;
		break;
	}

}
int Tetris::punkty()
{
	return config.ilosc_pkt;
}
Obsluga_klocka* Tetris::get_klocek()
{
	return &klocek;
}

//private
void Tetris::zaktualizuj_pkt(int usuniete_wiersze)
{
	for (int i = 1; i <= usuniete_wiersze; i++)
		config.ilosc_pkt += i;
}