#pragma once
// plansza jest ustawiona w odwróconym uk³adzie kartezjañskim (oœ y jest skierowana w dó³)
// pkt (0,0) znajduje siê w lewym górnym rogu

/////////	Config		//////////////////////////////////////////
const int EKRAN_STARTOWY = 1;	// 1-powitalny, 2-gra
const int FPS = 100;
const int ILOSC_POZIOMOW = 14;
/////////	Plansza		//////////////////////////////////////////
const int MAXX = 595;
const int MAXY = 500;
const int PLANSZA_OFFSET = 10;
/////////	Pilka		//////////////////////////////////////////
const int PILKA_PROMIEN = 7;
const double PILKA_SPEED = 1.0;
const int PILKA_MAX_ILOSC = 15;
/////////	Klocki		//////////////////////////////////////////
const int KLOCEK_WYMIAR_X = 35;
const int KLOCEK_WYMIAR_Y = 22;
const int KLOCEK_ILOSC_X = MAXX / KLOCEK_WYMIAR_X;
const int KLOCEK_ILOSC_Y = (MAXY / 3 * 2) / KLOCEK_WYMIAR_Y;
const int ODLEGLOSC_MIEDZY_KLOCKAMI = 1;
/////////	Paletka		//////////////////////////////////////////
const int PALETKA_SZEROKOC = KLOCEK_WYMIAR_X * 3;
const int PALETKA_WYSOKOSC = KLOCEK_WYMIAR_Y / 8;
const int PALETKA_POLOZENIE_Y = MAXY - 30;
const int PALETKA_POLOZENIE_X = MAXX/2;
const int PALETKA_SPEED = 12;
const int PALETKA_MAX_ZMIANA_KATA_ODBICIA = 70; // w stopniach
/////////	Bonusy		//////////////////////////////////////////
const double SZYBKOSC_OPADANIA_KLOCKA_Z_BONUSEM = PILKA_SPEED * 2;
const int WYMIARY_KLOCKA_BONUS = KLOCEK_WYMIAR_Y /2;
const int SZANSA_NA_WYLOSOWANIE_BONUSU = 15; // %
const int BELKA_NIESMIERTELNOSCI_POLOZENIE_Y = PALETKA_POLOZENIE_Y + PLANSZA_OFFSET;

const int CZAS_NIESMIERTELNOSCI = 5; // sekundy (pozioma linia na dole)
const int CZAS_MODYFIKACJI_SZEROKOSCI_PALETKI = 10;
const int CZAS_ZMIANY_TEMPA_PILEK = 5;

const int DODATKOWE_PILKI = 2;
const double WSPOLCZYNNIK_MODYFIKACJI_PALETKI = 2;
const double WSPOLCZYNNIK_MODYFIKACJI_SZYBKOSCI_PILEK = 1.2;