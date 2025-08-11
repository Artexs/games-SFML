#include "modyfikuj_dane.h"

ModyfikujDane::ModyfikujDane(Dane* p_dane)
	:dane(p_dane)
{
}

void ModyfikujDane::level(int p_level)
{
	prepareEnviro();
	////// pilki
	double mod_szybkosc_pilki = static_cast<double> (p_level) / 8 + 1;
	dane->pilki.push_back(Pilka(PILKA_SPEED * mod_szybkosc_pilki));

	///// plansza z klockami
	for (int x = 0; x < KLOCEK_ILOSC_X; x++)
		for (int y = 0; y < KLOCEK_ILOSC_Y; y++)
			dane->id_klocka[x][y] = p_level;

	for (int x = 0; x < KLOCEK_ILOSC_X; x++)
	{
		dane->id_klocka[x][0] = 0;
		dane->id_klocka[x][1] = 0;
		dane->id_klocka[x][KLOCEK_ILOSC_Y / 2 + 1] = 0;
	}
	for (int y = 0; y < KLOCEK_ILOSC_Y; y++)
	{
		dane->id_klocka[0][y] = 0;
		dane->id_klocka[KLOCEK_ILOSC_X - 1][y] = 0;
		dane->id_klocka[KLOCEK_ILOSC_X / 2][y] = 0;
	}
}
void ModyfikujDane::odblokujPoziomy()
{
	for (int i = 0; i < ILOSC_POZIOMOW; i++)
		dane->dostepne_poziomy[i] = true;
}

void ModyfikujDane::prepareEnviro()
{
	//paletka
	dane->paletka.x = PALETKA_POLOZENIE_X;
	dane->paletka.y = PALETKA_POLOZENIE_Y;
	dane->paletka.width = PALETKA_SZEROKOC / 2;
	//pilki
	dane->pilki.erase(dane->pilki.begin(), dane->pilki.end());
	//klocki z bonusami
	dane->bonusy_klocki.erase(dane->bonusy_klocki.begin(), dane->bonusy_klocki.end());
	//struktura z aktywnymi bonusami
	dane->aktywne_bonusy.czas_koniec_niesmiertelnosc = 0;
	dane->aktywne_bonusy.aktywna_niesmiertelnosc = false;
	dane->aktywne_bonusy.czas_szerokosc_paletki.erase(dane->aktywne_bonusy.czas_szerokosc_paletki.begin(), dane->aktywne_bonusy.czas_szerokosc_paletki.end());
	dane->aktywne_bonusy.czas_szybkosc_pilek.erase(dane->aktywne_bonusy.czas_szybkosc_pilek.begin(), dane->aktywne_bonusy.czas_szybkosc_pilek.end());
	//start planszy
	dane->pusc_pilke_rozpocznij_gre = false;
}
