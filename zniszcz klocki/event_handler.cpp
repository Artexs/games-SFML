#include "event_handler.h"

EventHandler::EventHandler(Dane* p_dane, sf::RenderWindow* p_okno, Fizyka* p_fizyka)
    :dane(p_dane)
    ,okno(p_okno)
    ,fizyka(p_fizyka)
{
}
void EventHandler::Input()
{
    while (okno->pollEvent(event))
    {
        global();

        switch (dane->nr_menu)
        {
        case 1:
            ekranPowitalny();
            break;
        case 2:
            gra();
            break;
        case 3:
            pauza();
            break;
        case 4:
            restart();
            break;
        case 5:
            wyjscie();
            break;
        case 6:
            przegrales();
            break;
        case 7:
            nowyPoziom();
            break;
        case 8:
            wygrales();
            break;
        }
    }
}

void EventHandler::global()
{
    if (event.type == sf::Event::Closed)
        okno->close();

    if (event.type == sf::Event::KeyPressed
        && sf::Keyboard::isKeyPressed(key::O)
        && sf::Keyboard::isKeyPressed(key::S)
        && sf::Keyboard::isKeyPressed(key::Z)
        && sf::Keyboard::isKeyPressed(key::U)
        && sf::Keyboard::isKeyPressed(key::S)
        && sf::Keyboard::isKeyPressed(key::T))
        dane->oszust = true;

    if(dane->oszust && keyPressed(key::F1))
            fizyka->modyfikuj_dane.odblokujPoziomy();
}
void EventHandler::ekranPowitalny()
{
    if (keyPressed(key::Enter))
        dane->nr_menu = 2;  //gra
    if (keyPressed(key::Escape))
        dane->nr_menu = 5;  //wyjscie
}
void EventHandler::gra()
{
    if (keyPressed(key::Left))
        fizyka->PaletkaLewo();
    if (keyPressed(key::Right))
        fizyka->PaletkaPrawo();
    if (keyPressed(key::Down))
        fizyka->Start();
    if (keyPressed(key::Escape))
        dane->nr_menu = 3;  // pauza

    if (dane->oszust)
    {
        if (keyPressed(key::Num6))
            fizyka->bonusy.test(0);
        if (keyPressed(key::Num1))
            fizyka->bonusy.test(1);
        if (keyPressed(key::Num2))
            fizyka->bonusy.test(2);
        if (keyPressed(key::Num3))
            fizyka->bonusy.test(3);
        if (keyPressed(key::Num4))
            fizyka->bonusy.test(4);
        if (keyPressed(key::Num5))
            fizyka->bonusy.test(5);

        if (keyPressed(key::F1))
            fizyka->modyfikuj_dane.odblokujPoziomy();
    }
}
void EventHandler::pauza()
{
    if (keyPressed(key::Escape))
        dane->nr_menu = 2;  //gra
    if (keyPressed(key::W))
        dane->nr_menu = 5;  //wyjscie
    if (keyPressed(key::R))
        dane->nr_menu = 4;  //restart
    przygotujNastepnyLevel(key::Num1, 1);
    przygotujNastepnyLevel(key::Num2, 2);
    przygotujNastepnyLevel(key::Num3, 3);
    przygotujNastepnyLevel(key::Num4, 4);
    przygotujNastepnyLevel(key::Num5, 5);
    przygotujNastepnyLevel(key::Num6, 6);
    przygotujNastepnyLevel(key::Num7, 7);
    przygotujNastepnyLevel(key::Num8, 8);
    przygotujNastepnyLevel(key::Num9, 9);
        
}
void EventHandler::nowyPoziom()
{
    if (keyPressed(key::Escape))
        dane->nr_menu = 3;  //pauza
    if (keyPressed(key::Enter) && dane->dostepne_poziomy[dane->nastepny_level-1] )
    {
        dane->nr_menu = 2;  // gra
        dane->aktualny_level = dane->nastepny_level;
        fizyka->RestartujPoziom();
    }
}
void EventHandler::restart()
{
    if (keyPressed(key::Escape))
        dane->nr_menu = 3;  //pauza
    if (keyPressed(key::Enter))
    {
        dane->nr_menu = 2;  // gra
        fizyka->RestartujPoziom();
    }
}
void EventHandler::wyjscie()
{
    if (keyPressed(key::Escape))
        dane->nr_menu = 3;  //pauza
    if (keyPressed(key::W))
        okno->close();
}
void EventHandler::przegrales()
{
    if (keyPressed(key::Enter)) // restart
    {
        dane->nr_menu = 2;  // gra
        fizyka->RestartujPoziom();
    }
    if (keyPressed(key::Escape))
        dane->nr_menu = 3;  //pauza
}
void EventHandler::wygrales()
{
    if (keyPressed(key::Escape))
        dane->nr_menu = 3;  //pauza
    if (keyPressed(key::Enter))
    {
        fizyka->RestartujPoziom();
        dane->nr_menu = 2;  //gra
    }
}

bool EventHandler::keyPressed(sf::Keyboard::Key key)
{
    if (event.type == sf::Event::KeyPressed && sf::Keyboard::isKeyPressed(key))
        return true;
    return false;
}
void EventHandler::przygotujNastepnyLevel(sf::Keyboard::Key key, int nr_levela)
{
    if (keyPressed(key))
    {
        dane->nastepny_level = nr_levela;
        dane->nr_menu = 7;  // nowy poziom
    }
}
