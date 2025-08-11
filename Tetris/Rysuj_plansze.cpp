#include "Rysuj_plansze.h"

Rysuj_plansze::Rysuj_plansze(sf::RenderWindow* wczytaj_okno, Dane* wczytaj_dane)
    :pomocniczy_klocek(false),
    okno(wczytaj_okno),
    dane(wczytaj_dane)
{
    wyglad_klockow_init(klocek, 8);
}
void Rysuj_plansze::rysuj()
{
    rysuj_plansze();
    rysuj_klocek();
    if(pomocniczy_klocek)
        rysuj_pomocniczy_klocek();
}
void Rysuj_plansze::dodatkowy_klocek(bool wlaczyc)
{
    pomocniczy_klocek = wlaczyc;
}

void Rysuj_plansze::wyglad_klockow_init(sf::RectangleShape* klocek, const int liczba_klockow)
{
    for (int i = 0; i < liczba_klockow; i++)
    {
        klocek[i].setSize(sf::Vector2f(22, 22));
        klocek[i].setOutlineColor(sf::Color::White);
        klocek[i].setOutlineThickness(1);
    }
    klocek[0].setFillColor(sf::Color::Black);
    klocek[1].setFillColor(sf::Color::Red);
    klocek[2].setFillColor(sf::Color(140, 140, 140, 255));
    klocek[3].setFillColor(sf::Color::Cyan);
    klocek[4].setFillColor(sf::Color::Yellow);
    klocek[5].setFillColor(sf::Color(255, 0, 255, 255));
    klocek[6].setFillColor(sf::Color::Blue);
    klocek[7].setFillColor(sf::Color::Green);
}
void Rysuj_plansze::rysuj_plansze()
{
    for (int i = 0; i < (*dane).MAXY; i++)
    {
        for (int j = 0; j < (*dane).MAXX; j++)
        {
            int nr_klocka = (*dane).plansza[j][i];
            klocek[nr_klocka].setPosition(sf::Vector2f((float)j * 23 + 10, (float)(19 - i) * 23 + 10));
            (*okno).draw(klocek[nr_klocka]);
        }
    }
}
void Rysuj_plansze::rysuj_klocek()
{
    for (int i = 0; i < 4; i++)
    {
        int nr_klocka = (*dane).aktualny_klocek.rodzaj_klocka;
        int x = (*dane).aktualny_klocek.x[i];
        int y = (*dane).aktualny_klocek.y[i];
        klocek[nr_klocka].setPosition(sf::Vector2f((float)x * 23 + 10, (float)(19 - y) * 23 + 10));
        (*okno).draw(klocek[nr_klocka]);
    }
}
void Rysuj_plansze::rysuj_pomocniczy_klocek()
{
    for (int i = 0; i < 4; i++)
    {
        int nr_klocka = (*dane).nastepny_klocek.rodzaj_klocka;
        int x = (*dane).nastepny_klocek.x[i];
        int y = (*dane).nastepny_klocek.y[i];
        klocek[nr_klocka].setPosition(sf::Vector2f((float)x * 23 + 300, (float)(19 - y) * 23 + 300));
        (*okno).draw(klocek[nr_klocka]);
    }
}
