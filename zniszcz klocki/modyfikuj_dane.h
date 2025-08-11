#pragma once
#include "dane.h"
#include "LOG.h"
class ModyfikujDane
{
public:
	ModyfikujDane(Dane*);
	void level(int);
	void odblokujPoziomy();
private:
	void prepareEnviro(); // pilka, paletka, zmienne
	Dane* dane;
};

