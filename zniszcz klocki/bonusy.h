#pragma once
#include "dane.h"
#include <stdlib.h>
#include <time.h>
class Bonusy
{
public:
	Bonusy(Dane*);
	void PrzetworzBonusy();

	void LosujDodajKlocekBonus(int x, int y);
	void test(int);
	void ZebranoBonus(int nr_bonusu);

private:
	void ZmienPredkoscPilek();
	double ModyfikatorSzybkosciPilek();
	void ModyfikatorSzerokosciPaletki();
	void NiesmiertelnoscAktywna();

	Dane* m_dane;
};

