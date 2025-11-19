#ifndef _PACK
#define _PACK
#include "Candy.h"

/*
Class pour un bonbon spécial "sachet" (Pack) formé lorsque l'on fait deux combinaisons qui se touchent.
Ce bonbon suprimera les 8 bonbons autour de lui 2 fois avant de disparaitre.
Auteur: Estevan Schmitt
*/
class Pack : public Candy
{
	RectangleShape pack_; //support de la texture du sachet
	Texture texture_; //texture du sachet
public:
	//constructeur, type est le type du bonbon, posx et posy sont ses postions sur les axes x et y:
	Pack( int type, float posx, float posy);
	//méthode pour bouger le sachet en meme temps que le bonbon, newpos est la nouvelle position du bonbon:
	void move(Vector2f newpos);
	//méthode pour dessiner le sachet en plus du bonbon, window est la fentre:
	void draw(RenderWindow& window);
	//méthode pour obtenir le pouvoir du bonbon, l'entier renvoyé représente ce pouvoir:
	int getPower() const override { return 3; };
};
#endif // !_PACK