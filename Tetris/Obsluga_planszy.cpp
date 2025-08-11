#include "Obsluga_planszy.h"


Obsluga_planszy::Obsluga_planszy(Dane* wczytaj_dane)
	:grawitacja(false),
	dane(wczytaj_dane)
{
	czysc_plansze();
}
void Obsluga_planszy::zapisz_klocek()
{
	for (int i = 0; i < 4; i++)
		(*dane).plansza[(*dane).aktualny_klocek.x[i]][(*dane).aktualny_klocek.y[i]] = (*dane).aktualny_klocek.rodzaj_klocka;
}
int Obsluga_planszy::znajdz_usun_pelne_wiersze()
{
	int usuniete_wiersze = 0;
	for (int i = 0; i < (*dane).MAXY; i++)
	{
		bool wiersz_pelny = true;
		for (int j = 0; j < (*dane).MAXX; j++)
			if ((*dane).plansza[j][i] == 0)
			{
				wiersz_pelny = false;
				break;
			}

		if (wiersz_pelny)
		{
			if (grawitacja)
			{
				usuniete_wiersze += grawitacja_usun_pelne_wiersze();
				break;
			}

			usun_wiersz(i--);
			usuniete_wiersze++;
		}
	}
	return usuniete_wiersze;
}
bool Obsluga_planszy::przegrales()
{
	bool koniec_gry = false;
	for (int x = 0; x < (*dane).MAXX; x++)
		if ((*dane).plansza[x][19] != 0)
			koniec_gry = true;
	return koniec_gry;
}
void Obsluga_planszy::czysc_plansze()
{
	for (int i = 0; i < (*dane).MAXY + 1; i++)
		for (int j = 0; j < (*dane).MAXX; j++)
			(*dane).plansza[j][i] = 0;
}
void Obsluga_planszy::wlacz_tryb(bool wlacz_tryb_2)
{
	grawitacja = wlacz_tryb_2;
}

int Obsluga_planszy::grawitacja_usun_pelne_wiersze()
{
	for (int x = 0; x < (*dane).MAXX; x++)
	{
		int ile_wierszy_przesunieto = 0;
		for (int y = 0; y + ile_wierszy_przesunieto < (*dane).MAXY; y++)
		{
			while ((*dane).plansza[x][y + ile_wierszy_przesunieto] == 0)
				ile_wierszy_przesunieto++;
			(*dane).plansza[x][y] = (*dane).plansza[x][y+ile_wierszy_przesunieto];
		}
	}


	int usuniete_wiersze = 0;
	for (int i = 0; i < (*dane).MAXY; i++)
	{
		bool wiersz_pelny = true;
		for (int j = 0; j < (*dane).MAXX; j++)
			if ((*dane).plansza[j][i] == 0)
			{
				wiersz_pelny = false;
				break;
			}

		if (!wiersz_pelny)
			break;

		usun_wiersz(i--);
		usuniete_wiersze++;
	}
	return usuniete_wiersze;
}
void Obsluga_planszy::usun_wiersz(int nr_wiersza)
{
	for (int i = nr_wiersza; i < (*dane).MAXY; i++)	//kopiuje plansza[20] => plansza[19]
		for (int j = 0; j < (*dane).MAXX; j++)
			if ((*dane).plansza[j][i] != 0)
				(*dane).plansza[j][i] = (*dane).plansza[j][i + 1];
}