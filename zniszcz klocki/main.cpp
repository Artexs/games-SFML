#pragma comment(linker, "/SUBSYSTEM:windows /ENTRY:mainCRTStartup")
#include "engine.h"

int main()
{
    Engine gui;
    while (gui.okno_otwarte())
        gui.render_klatki();
    return 0;
}
