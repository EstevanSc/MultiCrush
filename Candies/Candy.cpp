#include "Candy.h"


/*
Class pour gérer les bonbons
Auteurs: Estevan Schmitt/Louis Invernizzi
*/
Candy::Candy(int type, float posx, float posy)
{
	/*
	Constructeur de Candy
	type est le type, posx et posy représentent la position du bonbon
	*/
	//initialisation des variablels:
	type_ = type;
	used_ = 0;
	newPower_ = false;
	//mise en place de l'affichage:
	shape_ = new RectangleShape(Vector2f(40, 40));
	std::ifstream graphics("Config/Settings.txt");
	getline(graphics, graphicSet_);
	graphicSet_.clear();
	getline(graphics, graphicSet_);
	graphics.close();
	shape_->setOutlineColor(Color::Yellow);
	shape_->setOutlineThickness(0);
	shape_->setOrigin(Vector2f(20, 20));
	shape_->setPosition(Vector2f(posx, posy));
	shape_->setTexture(textureManager_.getTexture(type));
}

Candy::~Candy()
{
	/*
	destructeur de Candy
	*/
	delete shape_;
}

void Candy::move(Vector2f newpos)
{
	/*
	méthode pour bouger le bonbon
	*/
	shape_->move(newpos-shape_->getPosition());
}

void Candy::draw(RenderWindow& window)
{
	/*
	méthode pour dessiner le bonbon
	*/
	window.draw(*shape_);
}

bool Candy::isIn(Vector2f mousePosView_)
{
	/*
	méthode pour verifier si la position de la souris(mousePosView_) est sur le bonbon
	*/
	return shape_->getGlobalBounds().contains(mousePosView_);
}

void Candy::setType(int type)
{
	/*
	méthode pour changer le type du bonbon
	*/
	type_ = type;
}
void Candy::setnewPower(bool newPower)
{
	/*
	méthode pour changer la valeur de newPower_
	newPower est le booléen représentant si le bonbon vient de devenir un super bonbon ou non.
	*/
	newPower_ = newPower;
}

void Candy::resetTexture()
{
	/*
	méthode pour demander au textureManager de recharger ses textures
	*/
	textureManager_.reset();
}

void Candy::reloadTexture()
{
	/*
	méthode pour recharger les textures
	*/
	//rechargement des textures:
	textureManager_.reload();
	//destruction de l'ancienne texture:
	delete shape_;
	shape_ = new RectangleShape(Vector2f(40, 40));
	//mise en place de la nouvelle texture:
	std::ifstream graphics("Config/Settings.txt");
	getline(graphics, graphicSet_);
	graphicSet_.clear();
	getline(graphics, graphicSet_);
	graphics.close();
	shape_->setOutlineColor(Color::Yellow);
	shape_->setOutlineThickness(0);
	shape_->setPosition(Vector2f(480.f,270.f));
	shape_->setOrigin(Vector2f(20, 20));
	shape_->setTexture(textureManager_.getTexture(type_));
}