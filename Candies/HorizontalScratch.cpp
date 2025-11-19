#include "HorizontalScratch.h"
/*
Class pour un bonbon spécial "rayé" formé losque l'on fait un colonne de 4 bonbons.
ce bonbon surpprime les bonbons sur sa ligne lorsqu'il est supprimé.
Auteur: Estevan Schmitt
*/
HorizontalScratch::HorizontalScratch(int type, float posx, float posy) : Candy(type,posx,posy), shape3_(Vector2f(40, 40))
{
	/*
	constructeur de HorizontalScratch
	type est le type, posx et posy représentent la position du bonbon
	*/
	//chargement de la texture de la rayure:
	texture_.loadFromFile("Assets/GraphicSet/" + getGraphicSet() + "/HorizontalScratch.png");
	texture_.setSmooth(true);
	shape3_.setTexture(&texture_);
	//mise de newPower à true:
	setnewPower(true);
}

void HorizontalScratch::move(Vector2f newpos)
{
	/*
	mouvement du bonbon rayé horizontal
	*/
	Candy::move(newpos);
	shape3_.setPosition(Vector2f(newpos.x - shape3_.getSize().x / 2, newpos.y - shape3_.getSize().y / 2)); //mouvement de la rayure
}

void HorizontalScratch::draw(RenderWindow& window)
{
	/*
	dessin du bonbon rayé horizontal
	*/
	Candy::draw(window);
	window.draw(shape3_); //dessin de la rayure
}
