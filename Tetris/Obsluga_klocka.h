#pragma once
#include "Dane.h"
#include <time.h> 
#include <stdlib.h>

class Obsluga_klocka
{
public:
	Obsluga_klocka(Dane* wczytaj_dane);
	void nowy_klocek();

	bool dol();
	void prawo();
	void lewo();
	void obrot();
	void poloz_na_dole();


private:
	int losuj_rodzaj_klocka();
	void wybierz_nowy_klocek(int rodzaj_klocka);
	void klocek_I();
	void klocek_T();
	void klocek_O();
	void klocek_L();
	void klocek_J();
	void klocek_S();
	void klocek_Z();


	bool ruchomy_dol();
	bool ruchomy_prawo();
	bool ruchomy_lewo();
	bool mozliwy_obrot(Dane* temp_dane);

	Dane* dane;
};