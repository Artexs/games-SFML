#include "engine.h"
//public
Engine::Engine()
    : fizyka(&dane)
    , rysuj_menu(&dane, &okno)
    , event_handler(&dane, &okno, &fizyka)
{
    okno.create(sf::VideoMode(MAXX + 2* PLANSZA_OFFSET, MAXY+2* PLANSZA_OFFSET), "Zbij klocki");
    okno.sf::Window::setFramerateLimit(FPS);
}

void Engine::render_klatki()
{
    event_handler.Input();
    okno.clear(sf::Color(100, 100, 100, 255));
    rysujKlatke();
    okno.display();
}
bool Engine::okno_otwarte()
{
    return okno.isOpen();
}

//private
void Engine::rysujKlatke()
{
    switch (dane.nr_menu)
    {
    case 1:
        rysuj_menu.ekranPowitalny();
        break;
    case 2: //gra
        fizyka.Gra();
        
        rysuj_menu.plansza();

        if (fizyka.Przegrales())
            dane.nr_menu = 6;   // przegrales
        break;
    case 3:
        rysuj_menu.pauseMenu();
        break;
    case 4:
        rysuj_menu.restart();
        break;
    case 5:
        rysuj_menu.wyjscieMenu();
        break;
    case 6:
        rysuj_menu.przegrales();
        break;
    case 7:
        rysuj_menu.nowyPoziom();
        break;
    case 8:
        rysuj_menu.wygrana();
        break;
    }
}



