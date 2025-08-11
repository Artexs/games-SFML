#include "dane.h"
#include <iostream>

Pilka::Pilka(double p_predkosc, double p_kat, double p_x, double p_y)
	:base_predkosc(p_predkosc)
	,predkosc(p_predkosc)
	,kat_odbicia(p_kat)
	,x(p_x)
	,y(p_y)
{
}

Paletka::Paletka(int p_width, int p_x, int p_y)
	:x(p_x)
	,y(p_y)
	,width(p_width)
	,base_width(p_width)
{
}

BonusyKlocki::BonusyKlocki(int p_nr_bonusu, int p_x, int p_y, int p_predkosc_y)
	:nr_bonusu(p_nr_bonusu)
	,x(p_x)
	,y(p_y)
	,predkosc_y(p_predkosc_y)
{
}

Dane::Dane()
{
	paletka = Paletka(PALETKA_SZEROKOC/2, MAXX/2, PALETKA_POLOZENIE_Y);

	Pilka pilka = Pilka();
	pilki.push_back(pilka);

	for (int i = 1; i < ILOSC_POZIOMOW; i++)
		dostepne_poziomy[i] = false;
	dostepne_poziomy[0] = true;
}
