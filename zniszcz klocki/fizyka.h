#pragma once
#include "dane.h"
#include <algorithm>
#include <iostream>
#include "modyfikuj_dane.h"
#include "kolizje_pilek.h"
#include "bonusy.h"
// fizyka operuje na odwroconym ukl wspolrzednych (y w dol), zaczyna sie w pkt (0,0)
class Fizyka
{
public:
	Bonusy bonusy;
	ModyfikujDane modyfikuj_dane;

	Fizyka(Dane*);
	void Gra();
	void PaletkaPrawo();
	void PaletkaLewo();
	bool Przegrales();
	void Start();
	void RestartujPoziom();
private:
	void Wygrana();
	bool SprawdzWygrana();
	void PrzesunPaletke(bool);
	void PrzesunBonus();
	void SprawdzKolizjePaletkaBonus();

	Dane* m_dane;
	KolizjePilek pilki;
	const double PI;

};

