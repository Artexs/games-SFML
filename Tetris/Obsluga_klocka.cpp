#include "Obsluga_klocka.h"

Obsluga_klocka::Obsluga_klocka(Dane* wczytaj_dane)
	:dane(wczytaj_dane)
{
	srand((unsigned int)time(NULL));
	//(*dane).aktualny_klocek.nastepny_klocek = losuj_rodzaj_klocka();
	nowy_klocek();
}
void Obsluga_klocka::nowy_klocek()
{
	Dane temp;
	temp.aktualny_klocek = (*dane).nastepny_klocek;
	wybierz_nowy_klocek(losuj_rodzaj_klocka());
	(*dane).nastepny_klocek = (*dane).aktualny_klocek;
	(*dane).aktualny_klocek = temp.aktualny_klocek;
}

bool Obsluga_klocka::dol()
{
	if (ruchomy_dol())
		for (int i = 0; i < 4; i++)
			(*dane).aktualny_klocek.y[i]--;
	else
		return false;
	return true;
}
void Obsluga_klocka::prawo()
{
	if (ruchomy_prawo())
		for (int i = 0; i < 4; i++)
			(*dane).aktualny_klocek.x[i]++;
}
void Obsluga_klocka::lewo()
{
	if (ruchomy_lewo())
		for (int i = 0; i < 4; i++)
			(*dane).aktualny_klocek.x[i]--;
}
void Obsluga_klocka::obrot()
{
	int x = (*dane).aktualny_klocek.x[1];
	int y = (*dane).aktualny_klocek.y[1];
	Dane dane_temp;

	for (int i = 0; i < 4; i++)
	{
		int roznica_x = (*dane).aktualny_klocek.x[i] - x;
		int roznica_y = (*dane).aktualny_klocek.y[i] - y;

		dane_temp.aktualny_klocek.x[i] = x + roznica_y;
		dane_temp.aktualny_klocek.y[i] = y - roznica_x;
	}

	if( mozliwy_obrot(&dane_temp) )
		for (int i = 0; i < 4; i++)
		{
			(*dane).aktualny_klocek.x[i] = dane_temp.aktualny_klocek.x[i];
			(*dane).aktualny_klocek.y[i] = dane_temp.aktualny_klocek.y[i];
		}
}
void Obsluga_klocka::poloz_na_dole()
{
	while (ruchomy_dol())
		for (int i = 0; i < 4; i++)
			(*dane).aktualny_klocek.y[i]--;
}

int Obsluga_klocka::losuj_rodzaj_klocka()
{
	return (rand() % 7) + 1;
}
void Obsluga_klocka::wybierz_nowy_klocek(int rodzaj_klocka)
{
	switch (rodzaj_klocka)
	{
	case 1:
		klocek_I();
		break;
	case 2:
		klocek_T();
		break;
	case 3:
		klocek_O();
		break;
	case 4:
		klocek_L();
		break;
	case 5:
		klocek_J();
		break;
	case 6:
		klocek_S();
		break;
	case 7:
		klocek_Z();
		break;
	default:
		break;
	}
}

void Obsluga_klocka::klocek_I()
{
	(*dane).aktualny_klocek.x[0] = ((*dane).MAXX / 2);
	(*dane).aktualny_klocek.y[0] = (*dane).MAXY - 1;
	(*dane).aktualny_klocek.x[1] = ((*dane).MAXX / 2);
	(*dane).aktualny_klocek.y[1] = (*dane).MAXY - 2;
	(*dane).aktualny_klocek.x[2] = ((*dane).MAXX / 2);
	(*dane).aktualny_klocek.y[2] = (*dane).MAXY - 3;
	(*dane).aktualny_klocek.x[3] = ((*dane).MAXX / 2);
	(*dane).aktualny_klocek.y[3] = (*dane).MAXY - 4;
	(*dane).aktualny_klocek.rodzaj_klocka = 1;
}
void Obsluga_klocka::klocek_T()
{
	(*dane).aktualny_klocek.x[0] = ((*dane).MAXX / 2)-1;
	(*dane).aktualny_klocek.y[0] = (*dane).MAXY - 1;
	(*dane).aktualny_klocek.x[1] = ((*dane).MAXX / 2);
	(*dane).aktualny_klocek.y[1] = (*dane).MAXY - 1;
	(*dane).aktualny_klocek.x[2] = ((*dane).MAXX / 2)+1;
	(*dane).aktualny_klocek.y[2] = (*dane).MAXY - 1;
	(*dane).aktualny_klocek.x[3] = ((*dane).MAXX / 2);
	(*dane).aktualny_klocek.y[3] = (*dane).MAXY - 2;
	(*dane).aktualny_klocek.rodzaj_klocka = 2;
}
void Obsluga_klocka::klocek_O()
{
	(*dane).aktualny_klocek.x[0] = ((*dane).MAXX / 2);
	(*dane).aktualny_klocek.y[0] = (*dane).MAXY - 1;
	(*dane).aktualny_klocek.x[1] = ((*dane).MAXX / 2)+1;
	(*dane).aktualny_klocek.y[1] = (*dane).MAXY - 1;
	(*dane).aktualny_klocek.x[2] = ((*dane).MAXX / 2);
	(*dane).aktualny_klocek.y[2] = (*dane).MAXY - 2;
	(*dane).aktualny_klocek.x[3] = ((*dane).MAXX / 2)+1;
	(*dane).aktualny_klocek.y[3] = (*dane).MAXY - 2;
	(*dane).aktualny_klocek.rodzaj_klocka = 3;
}
void Obsluga_klocka::klocek_L()
{
	(*dane).aktualny_klocek.x[0] = ((*dane).MAXX / 2);
	(*dane).aktualny_klocek.y[0] = (*dane).MAXY - 1;
	(*dane).aktualny_klocek.x[1] = ((*dane).MAXX / 2);
	(*dane).aktualny_klocek.y[1] = (*dane).MAXY - 2;
	(*dane).aktualny_klocek.x[2] = ((*dane).MAXX / 2);
	(*dane).aktualny_klocek.y[2] = (*dane).MAXY - 3;
	(*dane).aktualny_klocek.x[3] = ((*dane).MAXX / 2) + 1;
	(*dane).aktualny_klocek.y[3] = (*dane).MAXY - 3;
	(*dane).aktualny_klocek.rodzaj_klocka = 4;
}
void Obsluga_klocka::klocek_J()
{
	(*dane).aktualny_klocek.x[0] = ((*dane).MAXX / 2);
	(*dane).aktualny_klocek.y[0] = (*dane).MAXY - 1;
	(*dane).aktualny_klocek.x[1] = ((*dane).MAXX / 2);
	(*dane).aktualny_klocek.y[1] = (*dane).MAXY - 2;
	(*dane).aktualny_klocek.x[2] = ((*dane).MAXX / 2)-1;
	(*dane).aktualny_klocek.y[2] = (*dane).MAXY - 3;
	(*dane).aktualny_klocek.x[3] = ((*dane).MAXX / 2);
	(*dane).aktualny_klocek.y[3] = (*dane).MAXY - 3;
	(*dane).aktualny_klocek.rodzaj_klocka = 5;
}
void Obsluga_klocka::klocek_S()
{
	(*dane).aktualny_klocek.x[0] = ((*dane).MAXX / 2) + 1;
	(*dane).aktualny_klocek.y[0] = (*dane).MAXY - 1;
	(*dane).aktualny_klocek.x[1] = ((*dane).MAXX / 2);
	(*dane).aktualny_klocek.y[1] = (*dane).MAXY - 1;
	(*dane).aktualny_klocek.x[2] = ((*dane).MAXX / 2) - 1;
	(*dane).aktualny_klocek.y[2] = (*dane).MAXY - 2;
	(*dane).aktualny_klocek.x[3] = ((*dane).MAXX / 2);
	(*dane).aktualny_klocek.y[3] = (*dane).MAXY - 2;
	(*dane).aktualny_klocek.rodzaj_klocka = 6;
}
void Obsluga_klocka::klocek_Z()
{
	(*dane).aktualny_klocek.x[0] = ((*dane).MAXX / 2) - 1;
	(*dane).aktualny_klocek.y[0] = (*dane).MAXY - 1;
	(*dane).aktualny_klocek.x[1] = ((*dane).MAXX / 2);
	(*dane).aktualny_klocek.y[1] = (*dane).MAXY - 1;
	(*dane).aktualny_klocek.x[2] = ((*dane).MAXX / 2);
	(*dane).aktualny_klocek.y[2] = (*dane).MAXY - 2;
	(*dane).aktualny_klocek.x[3] = ((*dane).MAXX / 2) +1;
	(*dane).aktualny_klocek.y[3] = (*dane).MAXY - 2;
	(*dane).aktualny_klocek.rodzaj_klocka = 7;
}

bool Obsluga_klocka::ruchomy_dol()
{
	for (int i = 0; i < 4; i++)
	{
		if ((*dane).aktualny_klocek.y[i] == 0)	//czy klocek na dole
			return false;

		int x = (*dane).aktualny_klocek.x[i];
		int y = (*dane).aktualny_klocek.y[i] - 1;
		if ((*dane).plansza[x][y] != 0)	// czy dol pusty
			return false;
	}
	return true;
}
bool Obsluga_klocka::ruchomy_prawo()
{
	for (int i = 0; i < 4; i++)
	{
		if ((*dane).aktualny_klocek.x[i] == (*dane).MAXX-1)	//czy klocek z prawej
			return false;

		int x = (*dane).aktualny_klocek.x[i] + 1;
		int y = (*dane).aktualny_klocek.y[i];
		if ((*dane).plansza[x][y] != 0)	// czy prawa pusta
			return false;
	}
	return true;
}
bool Obsluga_klocka::ruchomy_lewo()
{
	for (int i = 0; i < 4; i++)
	{
		if ((*dane).aktualny_klocek.x[i] == 0)	//czy klocek przy lewej scianie
			return false;

		int x = (*dane).aktualny_klocek.x[i] - 1;
		int y = (*dane).aktualny_klocek.y[i];
		if ((*dane).plansza[x][y] != 0)	// czy lewa pusta
			return false;
	}
	return true;
}
bool Obsluga_klocka::mozliwy_obrot(Dane* temp_dane)
{
	for (int i = 0; i < 4; i++)
	{
		int x = (*temp_dane).aktualny_klocek.x[i];
		int y = (*temp_dane).aktualny_klocek.y[i];
		if( (*dane).plansza[x][y] != 0 )
			return false;
	}
	return true;
}