#include "bonusy.h"

Bonusy::Bonusy(Dane* p_dane)
	:m_dane(p_dane)
{
	unsigned int time_value = static_cast<unsigned int> (time(NULL));
	srand(time_value);
}
void Bonusy::PrzetworzBonusy()
{
	ModyfikatorSzerokosciPaletki();
	ZmienPredkoscPilek();
	NiesmiertelnoscAktywna();
}

void Bonusy::LosujDodajKlocekBonus(int x, int y)
{
	int szansa_na_bonus = rand() % 100;
	if (szansa_na_bonus < SZANSA_NA_WYLOSOWANIE_BONUSU)
	{
		int nr_bonusu = rand() % 6;
		BonusyKlocki klocek_z_bonusem(nr_bonusu, x, y);
		m_dane->bonusy_klocki.push_back(klocek_z_bonusem);
	}
}
void Bonusy::test(int i)
{
	BonusyKlocki klocek_z_bonusem(i, MAXX/2, MAXY/4);
	m_dane->bonusy_klocki.push_back(klocek_z_bonusem);
}
void Bonusy::ZebranoBonus(int nr_bonusu)
{
	std::pair<int, double> temp_bonus;
	int czas = static_cast<int>(time(NULL));
	temp_bonus.first = czas;
	switch (nr_bonusu)
	{
	case 1:
		temp_bonus.first += CZAS_MODYFIKACJI_SZEROKOSCI_PALETKI;
		temp_bonus.second = WSPOLCZYNNIK_MODYFIKACJI_PALETKI;
		m_dane->aktywne_bonusy.czas_szerokosc_paletki.push_back(temp_bonus);
		break;
	case 2:
		temp_bonus.first += CZAS_MODYFIKACJI_SZEROKOSCI_PALETKI;
		temp_bonus.second = -WSPOLCZYNNIK_MODYFIKACJI_PALETKI;
		m_dane->aktywne_bonusy.czas_szerokosc_paletki.push_back(temp_bonus);
		break;
	case 3:
		if (m_dane->aktywne_bonusy.czas_koniec_niesmiertelnosc > czas)
			m_dane->aktywne_bonusy.czas_koniec_niesmiertelnosc += CZAS_NIESMIERTELNOSCI;
		else
			m_dane->aktywne_bonusy.czas_koniec_niesmiertelnosc = czas + CZAS_NIESMIERTELNOSCI;
		break;
	case 4:
		temp_bonus.first += CZAS_ZMIANY_TEMPA_PILEK;
		temp_bonus.second = -WSPOLCZYNNIK_MODYFIKACJI_SZYBKOSCI_PILEK;
		m_dane->aktywne_bonusy.czas_szybkosc_pilek.push_back(temp_bonus);
		break;
	case 5:
		temp_bonus.first += CZAS_ZMIANY_TEMPA_PILEK;
		temp_bonus.second = WSPOLCZYNNIK_MODYFIKACJI_SZYBKOSCI_PILEK;
		m_dane->aktywne_bonusy.czas_szybkosc_pilek.push_back(temp_bonus);
		break;
	}
}

void Bonusy::ZmienPredkoscPilek()
{
	double modyfikator_predkosci = ModyfikatorSzybkosciPilek();

	std::vector<Pilka>& pilki = m_dane->pilki;
	int size = pilki.size();
	for (int i = 0; i < static_cast<int>(pilki.size()); i++)
		pilki[i].predkosc = pilki[i].base_predkosc * modyfikator_predkosci;
}
double Bonusy::ModyfikatorSzybkosciPilek()
{
	double szybkosc_pilek = 1.0;
	std::vector<std::pair<int, double>>& v = m_dane->aktywne_bonusy.czas_szybkosc_pilek;

	int size = v.size();
	for (int i = 0; i < static_cast<int>(v.size()); i++)
	{
		if (v[i].first > time(NULL))
		{
			if(v[i].second>0)
				szybkosc_pilek *= v[i].second;
			else 
				szybkosc_pilek /= -v[i].second;
		}
		else
			v.erase(v.begin() + i);
	}

	if (szybkosc_pilek < 0.1)
		szybkosc_pilek = 0.1;
	if (szybkosc_pilek > 10.0)
		szybkosc_pilek = 10.0;
	return szybkosc_pilek;
}
void Bonusy::ModyfikatorSzerokosciPaletki()
{
	double szerokosc_paletki = 1.0;
	std::vector<std::pair<int, double>>& v = m_dane->aktywne_bonusy.czas_szerokosc_paletki;

	int size = v.size();
	for (int i = 0; i < size; i++)
		if (v[i].first > static_cast<int>(time(NULL)))
			if (v[i].second > 0)
				szerokosc_paletki *= v[i].second;
			else
				szerokosc_paletki /= -v[i].second;
				//szerokosc_paletki /= (-1) * v[i].second;


	m_dane->paletka.width = static_cast<int> (static_cast<double>(m_dane->paletka.base_width) * szerokosc_paletki);
}
void Bonusy::NiesmiertelnoscAktywna()
{
	int czas = static_cast<int> (time(NULL));
	if (m_dane->aktywne_bonusy.czas_koniec_niesmiertelnosc >= czas)
		m_dane->aktywne_bonusy.aktywna_niesmiertelnosc = true;
	else
		m_dane->aktywne_bonusy.aktywna_niesmiertelnosc = false;

}