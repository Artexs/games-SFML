#include "kolizje_pilek.h"

//public
KolizjePilek::KolizjePilek(Dane* p_dane, Bonusy* p_bonusy)
	:m_dane(p_dane)
	,m_bonusy(p_bonusy)
{
}
void KolizjePilek::WykonajRuchPilek()
{
	SprawdzKolizjePilek();
	PrzesunPilki();
}

void KolizjePilek::DodajPilki()
{
	int ilosc_pilek = m_dane->pilki.size();
	for (int i = 0; i < ilosc_pilek; i++)
		DodajPilki(m_dane->pilki[i]);
}
void KolizjePilek::DodajPilki(Pilka& p_pilka)
{					// Dodaj 2 pilki do kazdej istniejacej
	if (m_dane->pilki.size() < PILKA_MAX_ILOSC)
	{
		Pilka pilka(p_pilka.base_predkosc, p_pilka.kat_odbicia - 45, p_pilka.x, p_pilka.y);
		m_dane->pilki.push_back(pilka);
		pilka.kat_odbicia += 90;
		m_dane->pilki.push_back(pilka);
	}
}

//private
void KolizjePilek::SprawdzKolizjePilek()
{
	for (int i = 0; i < static_cast<int>(m_dane->pilki.size()); i++)
	{
		KolizjeObrzeza(m_dane->pilki[i]);
		KolizjePaletka(m_dane->pilki[i]);
		KolizjeKlocki(m_dane->pilki[i]);
		KolizjeNiesmiertelnosc(m_dane->pilki[i]);
		NormalizujKatOdbicia(m_dane->pilki[i]);	//ustawienie kata odbicia w przedziale <0,360)
		UsunPilkiPozaPlansza(i);
	}
}
void KolizjePilek::PrzesunPilki()
{
	int ile_pilek = m_dane->pilki.size();
	for (int i = 0; i < ile_pilek; i++)
	{
		Pilka& pilka = m_dane->pilki[i];
		pilka.x += PredkoscX(pilka);// .predkosc_x();
		pilka.y += PredkoscY(pilka);// .predkosc_y();
	}
}

void KolizjePilek::KolizjeObrzeza(Pilka& p_pilka)
{
	const int outline_thickness = 1;
	const int x = static_cast<int> (p_pilka.x);
	const int y = static_cast<int> (p_pilka.y);

	if (x < PILKA_PROMIEN + outline_thickness || x >= MAXX - PILKA_PROMIEN - outline_thickness)
		ZmienKierunekPilki(p_pilka, false);
	else if (y < PILKA_PROMIEN + outline_thickness)
		ZmienKierunekPilki(p_pilka, true);
}
void KolizjePilek::UsunPilkiPozaPlansza(int p_nr_pilki)
{
	const int outline_thickness = 1;
	const int y = static_cast<int> (m_dane->pilki[p_nr_pilki].y);
	if (y > MAXY - PILKA_PROMIEN - outline_thickness)
		m_dane->pilki.erase(m_dane->pilki.begin() + p_nr_pilki);
}
void KolizjePilek::KolizjePaletka(Pilka& p_pilka)
{
	int outline_thickness = 1;
	int paletka_x_min = m_dane->paletka.x - m_dane->paletka.width - outline_thickness;
	int paletka_x_max = m_dane->paletka.x + m_dane->paletka.width + outline_thickness;
	int paletka_y_min = m_dane->paletka.y - outline_thickness;
	int paletka_y_max = paletka_y_min + static_cast<int>(PILKA_SPEED);

	for (double kat = 0; kat <= 180; kat += 15)
	{
		int pilka_x = static_cast<int> (p_pilka.x + (PILKA_PROMIEN+ outline_thickness) * cos(kat / 90 * acos(0.0)) );
		int pilka_y = static_cast<int> (p_pilka.y + (PILKA_PROMIEN+ outline_thickness) * sin(kat / 90 * acos(0.0)) );
		
		if (p_pilka.kat_odbicia < 180)
			if (pilka_y >= paletka_y_min && pilka_y <= paletka_y_max)
				if (pilka_x >= paletka_x_min && pilka_x <= paletka_x_max)
				{
					int miejsce_odbicia = static_cast<int> ((pilka_x - m_dane->paletka.x) * 100 / m_dane->paletka.width);
					ZmienKierunekPilki(p_pilka, miejsce_odbicia);
					return;
				}
	}
}
void KolizjePilek::KolizjeKlocki(Pilka& p_pilka)
{
	int outline_thickness = 1;
	for (double kat = 0; kat < 360; kat += 30)
	{
		int pilka_x = static_cast<int> (p_pilka.x + (PILKA_PROMIEN + outline_thickness) * cos(kat / 90 * acos(0.0)));
		int pilka_y = static_cast<int> (p_pilka.y + (PILKA_PROMIEN + outline_thickness) * sin(kat / 90 * acos(0.0)));

		int klocek_x = pilka_x / KLOCEK_WYMIAR_X;
		int klocek_y = pilka_y / KLOCEK_WYMIAR_Y;

		if (klocek_x < KLOCEK_ILOSC_X && klocek_y < KLOCEK_ILOSC_Y)
			if(m_dane->id_klocka[klocek_x][klocek_y] > 0 
			&& pilka_x >= klocek_x * KLOCEK_WYMIAR_X
			&& pilka_y >= klocek_y * KLOCEK_WYMIAR_Y
			&& pilka_x <= (klocek_x + 1) * KLOCEK_WYMIAR_X - ODLEGLOSC_MIEDZY_KLOCKAMI
			&& pilka_y <= (klocek_y + 1) * KLOCEK_WYMIAR_Y - ODLEGLOSC_MIEDZY_KLOCKAMI)
			{
				int minx = pilka_x - klocek_x * KLOCEK_WYMIAR_X;
				int miny = pilka_y - klocek_y * KLOCEK_WYMIAR_Y;
				int maxx = (klocek_x + 1) * KLOCEK_WYMIAR_X - ODLEGLOSC_MIEDZY_KLOCKAMI - pilka_x;
				int maxy = (klocek_y + 1) * KLOCEK_WYMIAR_Y - ODLEGLOSC_MIEDZY_KLOCKAMI - pilka_y;

				if (std::min(minx, maxx) > std::min(miny, maxy))
					ZmienKierunekPilki(p_pilka, true);
				else
					ZmienKierunekPilki(p_pilka, false);
				
				m_dane->id_klocka[klocek_x][klocek_y]--;
				m_bonusy->LosujDodajKlocekBonus(pilka_x, pilka_y);
				break;
			}
	}
}
void KolizjePilek::KolizjeNiesmiertelnosc(Pilka& p_pilka)
{
	if (m_dane->aktywne_bonusy.aktywna_niesmiertelnosc)
	{
		double predkosc_y = PredkoscY(p_pilka);
		if ((p_pilka.y + predkosc_y + PILKA_PROMIEN >= BELKA_NIESMIERTELNOSCI_POLOZENIE_Y)
		 && (p_pilka.y + predkosc_y + PILKA_PROMIEN <= BELKA_NIESMIERTELNOSCI_POLOZENIE_Y + PLANSZA_OFFSET))
			if (predkosc_y > 0)
				ZmienKierunekPilki(p_pilka, true);
	}
}

void KolizjePilek::NormalizujKatOdbicia(Pilka& p_pilka)
{
	while (p_pilka.kat_odbicia < 0)
		p_pilka.kat_odbicia += 360;
	while (p_pilka.kat_odbicia >= 360)
		p_pilka.kat_odbicia -= 360;
}
void KolizjePilek::ZmienKierunekPilki(Pilka& p_pilka, bool p_odbicie_wzgledem_osi_x)
{
	if(p_odbicie_wzgledem_osi_x == true)	// zmiana kierunku wzgledem osi X
		p_pilka.kat_odbicia = - p_pilka.kat_odbicia;
	else									// zmiana kierunku wzgledem osi Y
  		p_pilka.kat_odbicia = 180 - p_pilka.kat_odbicia;
}
void KolizjePilek::ZmienKierunekPilki(Pilka& p_pilka, int p_procent_miejsce_odbicia) // podane w procentach <-100,100>
{
	int zmiana_kata = p_procent_miejsce_odbicia * PALETKA_MAX_ZMIANA_KATA_ODBICIA / 100;
	p_pilka.kat_odbicia = - p_pilka.kat_odbicia + zmiana_kata;
	if (p_pilka.kat_odbicia < -165)
		p_pilka.kat_odbicia = -165;
	else if(p_pilka.kat_odbicia > -15)
		p_pilka.kat_odbicia = -15;
}
double KolizjePilek::PredkoscX(Pilka& p_pilka)
{
	return cos(p_pilka.kat_odbicia / 90 * acos(0.0)) * p_pilka.predkosc;
}
double KolizjePilek::PredkoscY(Pilka& p_pilka)
{
	return sin(p_pilka.kat_odbicia / 90 * acos(0.0)) * p_pilka.predkosc;
}