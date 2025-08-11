#include "fizyka.h"

Fizyka::Fizyka(Dane* p_dane)
	:bonusy(p_dane)
	,modyfikuj_dane(p_dane)
	,m_dane(p_dane)
	,pilki(p_dane, &bonusy)
	,PI(2 * acos(0.0))
{
	modyfikuj_dane.level(1);
}

void Fizyka::Gra()
{
	if (m_dane->pusc_pilke_rozpocznij_gre)
	{
		bonusy.PrzetworzBonusy();
		pilki.WykonajRuchPilek();
		PrzesunBonus();
		SprawdzKolizjePaletkaBonus();
		Wygrana();
	}
}
void Fizyka::PaletkaPrawo()
{
	PrzesunPaletke(false);
}
void Fizyka::PaletkaLewo()
{
	PrzesunPaletke(true);
}
bool Fizyka::Przegrales()
{
	if (m_dane->pilki.empty())
	{
		RestartujPoziom();
		return true;
	}
	return false;
}
void Fizyka::Start()
{
	m_dane->pusc_pilke_rozpocznij_gre = true;
}
void Fizyka::RestartujPoziom()
{
	modyfikuj_dane.level(m_dane->aktualny_level);
}

void Fizyka::Wygrana()
{
	if (SprawdzWygrana())
	{
		m_dane->nr_menu = 8;	//menu wygranej
		m_dane->dostepne_poziomy[m_dane->aktualny_level] = true;
		m_dane->aktualny_level++;
		RestartujPoziom();
	}
}
bool Fizyka::SprawdzWygrana()
{
	for (int x = 0; x < KLOCEK_ILOSC_X; x++)
		for (int y = 0; y < KLOCEK_ILOSC_Y; y++)
			if (m_dane->id_klocka[x][y] > 0)
				return false;
	return true;
}
void Fizyka::PrzesunPaletke(bool kierunek_lewo)
{
	int& x = m_dane->paletka.x;
	int& width = m_dane->paletka.width;

	if (kierunek_lewo && x - width > 0)
		x -= PALETKA_SPEED;
	else if (!kierunek_lewo && x + width < MAXX - 1)
		x += PALETKA_SPEED;
}
void Fizyka::PrzesunBonus()
{
	std::vector<BonusyKlocki>& bonusy_klocki = m_dane->bonusy_klocki;
	for (int i = 0; i < static_cast<int>(bonusy_klocki.size()); i++)
		bonusy_klocki[i].y += bonusy_klocki[i].predkosc_y;
}
void Fizyka::SprawdzKolizjePaletkaBonus()
{
	std::vector<BonusyKlocki>& bonusy_klocki = m_dane->bonusy_klocki;
	const Paletka& paletka = m_dane->paletka;

	for (int i = 0; i < static_cast<int>(bonusy_klocki.size()); i++)
		if ((bonusy_klocki[i].y + WYMIARY_KLOCKA_BONUS >= paletka.y)
		&&  (bonusy_klocki[i].x + WYMIARY_KLOCKA_BONUS >= paletka.x - paletka.width)
		&&  (bonusy_klocki[i].y <= paletka.y + PALETKA_WYSOKOSC)
		&&  (bonusy_klocki[i].x < paletka.x + paletka.width))
		{
			int nr = bonusy_klocki[i].nr_bonusu;
			if (nr == 0)
				pilki.DodajPilki();
			else
				bonusy.ZebranoBonus(nr);

			bonusy_klocki.erase(bonusy_klocki.begin() + i);
		}
}
