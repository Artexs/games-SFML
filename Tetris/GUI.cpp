#include "GUI.h"
//public
GUI::GUI()
    :sterowanie(1),
    UI(&okno),
    tetris(&okno),
    klocek(tetris.get_klocek())
{
    okno.create(sf::VideoMode(640, 480), "Tetris");
    okno.sf::Window::setFramerateLimit(60);
}

void GUI::render_klatki()
{
    event_handler();
    okno.clear(sf::Color(100, 100, 100, 255));
    rysuj_klatke();
    okno.display();
}
bool GUI::czy_okno_otwarte()
{
    return okno.isOpen();
}

//private
void GUI::event_handler()
{
    sf::Event event;
    while (okno.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
            okno.close();

        if (event.type == sf::Event::KeyPressed && sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
            (*klocek).lewo();
        if (event.type == sf::Event::KeyPressed && sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
            (*klocek).prawo();
        if (event.type == sf::Event::KeyPressed && sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
            (*klocek).dol();
        if (event.type == sf::Event::KeyPressed && sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
            (*klocek).obrot();
        if (event.type == sf::Event::KeyPressed && sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
            (*klocek).poloz_na_dole();


        if (event.type == sf::Event::KeyPressed && sf::Keyboard::isKeyPressed(sf::Keyboard::Num1) && sterowanie == 1)
        {
            tetris.nowa_gra(1);
            sterowanie = 2;
        }
        if (event.type == sf::Event::KeyPressed && sf::Keyboard::isKeyPressed(sf::Keyboard::Num2) && sterowanie == 1)
        {
            tetris.nowa_gra(2);
            sterowanie = 2;
        }
        if (event.type == sf::Event::KeyPressed && sf::Keyboard::isKeyPressed(sf::Keyboard::Num3) && sterowanie == 1)
        {
            tetris.nowa_gra(3);
            sterowanie = 2;
        }

        if (event.type == sf::Event::KeyPressed && sf::Keyboard::isKeyPressed(sf::Keyboard::Escape) && sterowanie == 3)
            sterowanie = 2;
        if (event.type == sf::Event::KeyPressed && sf::Keyboard::isKeyPressed(sf::Keyboard::P))
            sterowanie = 3;
        if (event.type == sf::Event::KeyPressed && sf::Keyboard::isKeyPressed(sf::Keyboard::R) && sterowanie == 3)
            sterowanie = 4;
        if (event.type == sf::Event::KeyPressed && sf::Keyboard::isKeyPressed(sf::Keyboard::W) && sterowanie == 3)
            sterowanie = 5;
        if (event.type == sf::Event::KeyPressed && sf::Keyboard::isKeyPressed(sf::Keyboard::Escape) && (sterowanie == 4 || sterowanie == 5))
            sterowanie = 3;
        if (event.type == sf::Event::KeyPressed && sf::Keyboard::isKeyPressed(sf::Keyboard::Enter) && sterowanie == 4)
            sterowanie = 1;
        if (event.type == sf::Event::KeyPressed && sf::Keyboard::isKeyPressed(sf::Keyboard::Enter) && sterowanie == 5)
            okno.close();
    }
}
void GUI::rysuj_klatke()
{
    switch (sterowanie)
    {
    case 1: //ekran powitalny
        UI.ekran_powitalny();
        break;
    case 2: //gra
        tetris.frame();
        UI.zaktualizuj_liczbe_pkt(tetris.punkty());
        UI.rysuj_UI_tetris();
        break;
    case 3: //menu-pause
        UI.menu();
        break;
    case 4: //restart
        UI.menu_restart();
        break;
    case 5: //wyjscie
        UI.menu_wyjscie();
        break;
    }
}


