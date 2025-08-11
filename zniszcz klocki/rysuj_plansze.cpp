#include "rysuj_plansze.h"

RysujPlansze::RysujPlansze(Dane* p_dane, sf::RenderWindow* p_okno)
	:dane(p_dane)
    ,okno(p_okno)
{
    init();
}

void RysujPlansze::rysuj()
{
	rysujPlansze();
	rysujKlocki();
    rysujPilki();
	rysujPaletke();
    rysujBonusy();
    rysujNiesmiertelnosc();
}

void RysujPlansze::rysujPlansze()
{
    okno->draw(plansza);
}
void RysujPlansze::rysujKlocki()
{
    for(int x=0; x< KLOCEK_ILOSC_X; x++)
        for (int y = 0; y < KLOCEK_ILOSC_Y; y++)
            if (dane->id_klocka[x][y] != 0)
            {
                int id = dane->id_klocka[x][y]-1;
                float pos_x = static_cast<float> (x * KLOCEK_WYMIAR_X + PLANSZA_OFFSET);
                float pos_y = static_cast<float> (y * KLOCEK_WYMIAR_Y + PLANSZA_OFFSET);
                if (id >= 8)
                {
                    pos_x += 13.0;
                    pos_y += 5.5;
                }
                klocek[id].setPosition(sf::Vector2f(pos_x, pos_y));
                okno->draw(klocek[id]);
            }
}
void RysujPlansze::rysujPilki()
{
    int size = dane->pilki.size();
    for(int i=0; i<size; i++)
    {
        float pos_x = static_cast<float> (dane->pilki[i].x - PILKA_PROMIEN + PLANSZA_OFFSET);
        float pos_y = static_cast<float> (dane->pilki[i].y - PILKA_PROMIEN + PLANSZA_OFFSET);
        pilka.setPosition(sf::Vector2f(pos_x, pos_y));
        okno->draw(pilka);
        std::cout << "";
    }
}
void RysujPlansze::rysujPaletke()
{
    float x = static_cast<float> (dane->paletka.width * 2 + 1);
    float y = static_cast<float> (PALETKA_WYSOKOSC);
    paletka.setSize(sf::Vector2f(x, y));

    float pos_x = static_cast<float> (dane->paletka.x - dane->paletka.width + PLANSZA_OFFSET);
    float pos_y = static_cast<float> (dane->paletka.y + PLANSZA_OFFSET);
    paletka.setPosition(sf::Vector2f(pos_x, pos_y));
    okno->draw(paletka);
}
void RysujPlansze::rysujBonusy()
{
    for (int i = 0; i < static_cast<int>(dane->bonusy_klocki.size()); i++)
    {
        float pos_x = static_cast<float> (dane->bonusy_klocki[i].x);
        float pos_y = static_cast<float> (dane->bonusy_klocki[i].y);
        bonus[dane->bonusy_klocki[i].nr_bonusu].setPosition(sf::Vector2f(pos_x, pos_y));
        okno->draw(bonus[dane->bonusy_klocki[i].nr_bonusu]);
    }
}
void RysujPlansze::rysujNiesmiertelnosc()
{
    if(dane->aktywne_bonusy.aktywna_niesmiertelnosc)
        okno->draw(niesmiertelnosc);
}

void RysujPlansze::init()
{
    plansza.setPosition(sf::Vector2f(PLANSZA_OFFSET, PLANSZA_OFFSET));
    plansza.setSize(sf::Vector2f(MAXX, MAXY));
    plansza.setOutlineColor(sf::Color::Green);
    plansza.setFillColor(sf::Color(100, 100, 100, 255));
    plansza.setOutlineThickness(PLANSZA_OFFSET);

    ////////////////////////////////////////////////////////
    for (int i = 0; i < 8; i++)
    {
        klocek[i].setSize(sf::Vector2f(KLOCEK_WYMIAR_X - ODLEGLOSC_MIEDZY_KLOCKAMI, KLOCEK_WYMIAR_Y - ODLEGLOSC_MIEDZY_KLOCKAMI));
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

    for (int i = 8; i < 14; i++)
    {
        klocek[i].setSize(sf::Vector2f(WYMIARY_KLOCKA_BONUS, WYMIARY_KLOCKA_BONUS));
        klocek[i].setFillColor(sf::Color::White);
        klocek[i].setOutlineThickness(5);
    }
    klocek[8].setOutlineColor(sf::Color::Black);
    klocek[9].setOutlineColor(sf::Color::Red);
    klocek[10].setOutlineColor(sf::Color(140, 140, 140, 255));
    klocek[11].setOutlineColor(sf::Color::Cyan);
    klocek[12].setOutlineColor(sf::Color::Yellow);
    klocek[13].setOutlineColor(sf::Color(255, 0, 255, 255));

    ////////////////////////////////////////////////////////
    for (int i = 0; i < 6; i++)
    {
        bonus[i].setSize(sf::Vector2f(WYMIARY_KLOCKA_BONUS, WYMIARY_KLOCKA_BONUS));
        bonus[i].setFillColor(sf::Color::White);
        bonus[i].setOutlineThickness(5);
    }
    bonus[0].setOutlineColor(sf::Color::Black);
    bonus[1].setOutlineColor(sf::Color::Red);
    bonus[2].setOutlineColor(sf::Color(140, 140, 140, 255));
    bonus[3].setOutlineColor(sf::Color::Cyan);
    bonus[4].setOutlineColor(sf::Color::Yellow);
    bonus[5].setOutlineColor(sf::Color(255, 0, 255, 255));

    ////////////////////////////////////////////////////////
    pilka.setRadius(PILKA_PROMIEN);
    pilka.setOutlineColor(sf::Color::Black);
    pilka.setFillColor(sf::Color::White);
    pilka.setOutlineThickness(1);

    ////////////////////////////////////////////////////////
    paletka.setSize(sf::Vector2f(PALETKA_SZEROKOC, PALETKA_WYSOKOSC));
    paletka.setOutlineColor(sf::Color::White);
    paletka.setFillColor(sf::Color::Green);
    paletka.setOutlineThickness(1);

    ////////////////////////////////////////////////////////
    float pos_y = static_cast<float> (BELKA_NIESMIERTELNOSCI_POLOZENIE_Y + PLANSZA_OFFSET);
    niesmiertelnosc.setPosition(sf::Vector2f(0.0, pos_y));
    niesmiertelnosc.setSize(sf::Vector2f(MAXX+2*PLANSZA_OFFSET, KLOCEK_WYMIAR_Y/4));
    niesmiertelnosc.setOutlineColor(sf::Color::Green);
    niesmiertelnosc.setFillColor(sf::Color::Red);
    niesmiertelnosc.setOutlineThickness(2);
}
