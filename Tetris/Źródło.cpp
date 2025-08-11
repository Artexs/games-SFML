#pragma comment(linker, "/SUBSYSTEM:windows /ENTRY:mainCRTStartup")
#include "GUI.h"

int main()
{
    GUI gui;
    while (gui.czy_okno_otwarte())
        gui.render_klatki();
    return 0;
}
