#include "VerticalScratch.h"
/*
Class pour un bonbon spécial "rayé" formé losque l'on fait un ligne de 4 bonbons.
Ce bonbon surpprime les bonbons sur sa colonne lorsqu'il est supprimé.
Auteur: Estevan Schmitt
*/
VerticalScratch::VerticalScratch(int type, float posx, float posy) : Candy(type,posx,posy), shape3_(Vector2f(40,40))
{
	/*
	constructeur de VerticalScratch
	type est le type, posx et posy représentent la position du bonbon
	*/
	//chargement de la texture:
	texture_.loadFromFile("Assets/GraphicSet/" + getGraphicSet() + "/VerticalScratch.png");
	texture_.setSmooth(true);
	shape3_.setTexture(&texture_);
	//mise en place de newPower (champ de Candy)
	setnewPower(true);
}

void VerticalScratch::move(Vector2f newpos)
{
	/*
	méthode pour bouger le bonbon
	newpos est la nouvelel position
	*/
	//mouvement du bonbon:
	Candy::move(newpos);
	//mouvement de la rayure:
	shape3_.setPosition(Vector2f(newpos.x - shape3_.getSize().x / 2, newpos.y - shape3_.getSize().y / 2));
}

void VerticalScratch::draw(RenderWindow& window)
{
	/*
	méthode de dessin du bonbon
	window et fenetre
	*/
	//dessin du bonbon:
	Candy::draw(window);
	//dessiner la rayure:
	window.draw(shape3_);
}

