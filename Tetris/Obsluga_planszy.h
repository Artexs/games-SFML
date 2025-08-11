#pragma once
#include "Dane.h"

class Obsluga_planszy
{
public:
	Obsluga_planszy(Dane* wczytaj_dane);
	void zapisz_klocek();
	int znajdz_usun_pelne_wiersze();
	bool przegrales();
	void czysc_plansze();
	void wlacz_tryb(bool grawitacja);

private:
	int grawitacja_usun_pelne_wiersze();
	void usun_wiersz(int nr_wiersza);

	bool grawitacja;
	Dane* dane;
};