#ifndef _DISCO
#define _DISCO
#include "Candy.h"
/*
Class pour un bonbon spécial "Disco" obtenu en faisant un alignement de 5 bonbons.
Auteur: Estevan Schmitt
*/
class Disco: public Candy 
{
public:
	//constructeur,posx et posy représentent la position du bonbon :
	Disco(float posx, float posy);
	//méthode permettant d'identifier le pouvoir du bonbon, l'entier renvoyé représente le pouvoir du bonbon :
	int getPower() const { return 4; };
};
#endif // !_DISCO