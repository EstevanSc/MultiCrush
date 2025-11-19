#include "Disco.h"
/*
Class pour un bonbon spécial "Disco" obtenu en faisant un alignement de 5 bonbons.
Auteur: Estevan Schmitt
*/
Disco::Disco(float posx, float posy) : Candy(666,posx,posy)
{
	/*
	constructeur de Disco
	*/
	setnewPower(true); //mise en place de newPower_ à true car le pouvoir vient d'etre mis.
}
