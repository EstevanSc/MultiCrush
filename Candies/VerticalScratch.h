#ifndef _VERTICALSCRATCH
#define _VERTICALSCRATCH
#include "Candy.h"

/*
Class pour un bonbon spécial "rayé" formé losque l'on fait un ligne de 4 bonbons.
Ce bonbon surpprime les bonbons sur sa colonne lorsqu'il est supprimé.
Auteur: Estevan Schmitt
*/
class VerticalScratch : public Candy
{
	RectangleShape shape3_; //support de la texture de la rayure
	Texture texture_; //texture de la rayure
public:
	//constructeur, type est le type du bonbon, posx et posy sont ses position sur l'axe x et sur l'axe y:
	VerticalScratch(int type, float posx, float posy);
	//méthode pour le mouvement de la rayure en meme temps que le bonbon, newpos est la nouvelle position du bonbon:
	void move(Vector2f newpos);
	//méthode pour dessiner la rayure en plus du bonbon, window est la fenetre:
	void draw(RenderWindow& window);
	//méthode pour avoir le pouvoir du bonbon, l'entier renvoyé représente ce pouvoir: 
	int getPower() const { return 2; };
};
#endif // !_verticalScratch