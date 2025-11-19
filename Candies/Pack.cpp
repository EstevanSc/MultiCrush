#include "Pack.h"
/*
Class pour un bonbon spécial "sachet" (Pack) formé lorsque l'on fait deux combinaisons qui se touchent.
Ce bonbon suprimera les 8 bonbons autour de lui 2 fois avant de disparaitre.
Auteur: Estevan Schmitt
*/
Pack::Pack(int type, float posx, float posy):Candy(type,posx,posy), pack_(Vector2f(46, 46))
{
	/*
	Constructeur de Pack
	*/
	//chargement de la texture du sachet:
	texture_.loadFromFile("Assets/GraphicSet/" + getGraphicSet() + "/Portal.png");
	texture_.setSmooth(true);
	pack_.setTexture(&texture_);
	//mise en place du sachet:
	pack_.setPosition(getPosition()- Vector2f(23, 23));
	//application d'un filtre de couleur sur le sachet selon le type du bonbon:
	switch (getType()) {
		case 0 :
			pack_.setFillColor(Color(252,34,0));
			break;
		case 1:
			pack_.setFillColor(Color(0, 189, 255));
			break;
		case 2:
			pack_.setFillColor(Color::Yellow);
			break;
		case 3:
			pack_.setFillColor(Color(53, 255, 12));
			break;
		case 4:
			pack_.setFillColor(Color(170, 46, 255));
			break;
		case 5:
			pack_.setFillColor(Color(255, 166, 0));
			break;
		default:
			break;
	}
	//initialisation de used (car un sachet est utilisé 2 fois au lieu d'une):
	setUsed(-1);
	//newPower est mis à true:
	setnewPower(true);
}

void Pack::move(Vector2f newpos)
{
	/*
	mouvement du bonbon
	*/
	Candy::move(newpos);
	pack_.setPosition(Vector2f(newpos.x - pack_.getSize().x / 2, newpos.y - pack_.getSize().y / 2)); //bouger le sachet
}

void Pack::draw(RenderWindow& window)
{
	/*
	dessin du bonbon
	*/
	window.draw(pack_); //dessinner le sachet
	Candy::draw(window);
}