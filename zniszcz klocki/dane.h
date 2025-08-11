#pragma once
#include <vector>
#include <iostream>
#include <math.h>
#include "config.h"
// Bonusy
// 0 - dodatkowe 2 pilki
// 1 - szersza paletka
// 2 - wezsza paletka
// 3 - niezabijalny (dodatkowa linia na dole)
// 4 - zmniejsz tempo pilki
// 5 - zwieksz tempo pilki
struct Pilka
{
	Pilka(double p_predkosc = PILKA_SPEED, double p_kat = 90, double p_x = MAXX/2, double p_y = PALETKA_POLOZENIE_Y - 20);
	double base_predkosc;
	double predkosc;
	double kat_odbicia;
	double x;
	double y;
};
struct Paletka
{
	Paletka(int p_width = PALETKA_SZEROKOC/2, int p_x = PALETKA_POLOZENIE_X, int p_y = PALETKA_POLOZENIE_Y);
	int x;
	int y;
	int width;
	int base_width;
};
struct BonusyKlocki
{
	BonusyKlocki(int p_nr_bonusu, int p_x, int p_y, int p_predkosc_y = SZYBKOSC_OPADANIA_KLOCKA_Z_BONUSEM);
	int nr_bonusu;
	int x;
	int y;
	int predkosc_y;
};
struct AktywneBonusy
{
	int czas_koniec_niesmiertelnosc = 0;
	bool aktywna_niesmiertelnosc = true;
	std::vector<std::pair<int, double> > czas_szerokosc_paletki;	// <czas, mnoznik+/->
	std::vector<std::pair<int, double> > czas_szybkosc_pilek;		// <czas, mnoznik+/->
};

class Dane
{
public:
	Dane();
	int id_klocka[KLOCEK_ILOSC_X][KLOCEK_ILOSC_Y];
	Paletka paletka;
	std::vector<Pilka> pilki;
	std::vector<BonusyKlocki> bonusy_klocki;
	AktywneBonusy aktywne_bonusy;

	bool dostepne_poziomy[ILOSC_POZIOMOW];
	int nr_menu = EKRAN_STARTOWY;
	int aktualny_level = 1;
	int nastepny_level = 1;
	bool pusc_pilke_rozpocznij_gre = false;
	bool oszust = false;
private:

};

