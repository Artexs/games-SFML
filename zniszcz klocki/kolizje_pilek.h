#pragma once
#include "dane.h"
#include "bonusy.h"
#include <algorithm>

class KolizjePilek
{
public:
	KolizjePilek(Dane*, Bonusy*);

	void WykonajRuchPilek();
	void DodajPilki();	// wszystkie pilki
	void DodajPilki(Pilka& p_pilka);	//jedna pilka
private:
	void SprawdzKolizjePilek();
	void PrzesunPilki();

	void KolizjeObrzeza(Pilka&);
	void UsunPilkiPozaPlansza(int);
	void KolizjePaletka(Pilka&);
	void KolizjeKlocki(Pilka&);
	void KolizjeNiesmiertelnosc(Pilka&);

	void NormalizujKatOdbicia(Pilka&);
	void ZmienKierunekPilki(Pilka&, bool p_odbicie_wzgledem_osi_x);	// odbicie o 90st.
	void ZmienKierunekPilki(Pilka&, int p_procent_miejsce_odbicia);	// odbicie od paletki w % <-100,100>
	double PredkoscX(Pilka&);
	double PredkoscY(Pilka&);
	Dane* m_dane;
	Bonusy* m_bonusy;
};

