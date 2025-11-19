#ifndef _HORIZONTALSCRATCH
#define _HORIZONTALSCRATCH
#include "Candy.h"
/*
Class pour un bonbon spécial "rayé" formé losque l'on fait un colonne de 4 bonbons.
ce bonbon surpprime les bonbons sur sa ligne lorsqu'il est supprimé.
Auteur: Estevan Schmitt
*/
class HorizontalScratch : public Candy
{
	RectangleShape shape3_; //support pour la texture de la rayure
	Texture texture_; //texture de la rayure

public:
	//constructeur, type est le type du bonbon, posx et posy sont ses positions sur l'axe et l'axe y:
	HorizontalScratch(int type, float posx, float posy);
	//méthode pour bouger la rayure en meme temps que le bonbon, newpos et la nouvelle position du bonbon:
	void move(Vector2f newpos);
	//méthode pour dessinner la rayure en meme temps que le bonbon, window est fenetre:
	void draw(RenderWindow& window);
	//méthode pour obtenir le pouvoir du bonbon, l'entier renvoyé représente le pouvoir du bonbon:
	int getPower() const { return 1; };
};

#endif // !_HorizontalScratch