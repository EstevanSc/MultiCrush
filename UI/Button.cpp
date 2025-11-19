#include "Button.h"
#include <iostream>
#include <filesystem>
#include <algorithm>
#include <cctype>
using namespace sf;

/*
Cette class sert à créer des boutons. Ils doivent être sélectionnables et clicable par l'utilisateur.
Auteur: Estevan Schmitt
*/
Button::Button(float posx, float posy, std::string text, float xsize, float ysize)
{
	/*
	constructeur de Button
	posx,posy représentent la position du bonbon sur l'axe x et y, text repésente la chaine de charactère du text du bouton, xsize et ysize représente la largeur et la longueur du bouton.
	*/
	//font :
		// set up de la police static font_ si elle n'est pas encore chargée
	if (!font_.getInfo().family.size()) {
		namespace fs = std::filesystem;
		std::string fontsDir = "Assets/Fonts/";
		if(!fs::exists(fontsDir) ) {
			fontsDir = "./Fonts/";
		}
			std::string fontPath;
			for (const auto& entry : fs::directory_iterator(fontsDir)) {
				if (!entry.is_regular_file()) continue;
				std::string ext = entry.path().extension().string();
				std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c){ return std::tolower(c); });
				if (ext == ".ttf") {
					fontPath = entry.path().string();
					std::cout << "Font loaded from: " << fontPath << std::endl;
					break;
				}
				else {
					std::cerr << ext << " is not a valid font file." << std::endl;
				}
			}
		if (!fontPath.empty()){
			if (!font_.loadFromFile(fontPath)) {
				std::cerr << "Game: Failed to load font from " << fontPath << std::endl;
			}
		}
		else {
			std::cerr << "Game: No valid font file found in " << fontsDir << std::endl;
		}
	}
	//rectangle :
	rectangle_.setFillColor(Color::Transparent);
	rectangle_.setSize(Vector2f(xsize,ysize));
	rectangle_.setPosition(Vector2f(posx, posy));
	rectangle_.setOutlineThickness(3);
	rectangle_.setOutlineColor(Color(0, 0, 0, 255));
	rectangle_.setFillColor(Color(170, 170, 170, 85));
	//text :
	text_.setFont(font_);
	text_.setString(text);
	text_.setCharacterSize(24);
	text_.setOutlineColor(Color(0, 0, 0, 255));
	text_.setOutlineThickness(3);
	//placement texte : 
	FloatRect rectBounds = rectangle_.getLocalBounds();
	FloatRect textBounds = text_.getLocalBounds();
	rectangle_.setOrigin(Vector2f(rectBounds.left + rectBounds.width / 2.0f, rectBounds.top + rectBounds.height / 2.0f));
	text_.setOrigin(Vector2f(textBounds.left + textBounds.width / 2.0f, textBounds.top + textBounds.height / 2.0f));
	text_.setPosition(Vector2f(posx,posy));
}


void Button::select()
{
	/*
	cette méthode met le texte en jaune pour afficher la sélection
	*/
	if (text_.getFillColor() == Color::White)
	{
		text_.setFillColor(Color::Yellow);
	}
}

void Button::unselect()
{
	/*
	cette méthode met le texte en blanc pour afficher qu'il n'est pas sélectionné
	*/
	if(text_.getFillColor()==Color::Yellow)
	{
		text_.setFillColor(Color::White);
	}
}

void Button::draw(RenderWindow& window)
{
	/*
	cette méthode déssinne le bouton
	*/
	window.draw(rectangle_);
	window.draw(text_);
}

bool Button::isIn(Vector2f mousePosView_)
{
	/*
	cette méthode renvoi un bouléen pour dire si la position de la souris (mousePosView_) est sur le bouton ou non
	*/
	return rectangle_.getGlobalBounds().contains(mousePosView_);
}

void Button::setText(std::string text)
{
	/*
	cette méthode change le texte du bouton
	*/
	//initialistion des variables:
	float posx = text_.getPosition().x;
	float posy = text_.getPosition().y;
	//affectation du texte et actualistion de la position:
	text_.setString(text);
	FloatRect textBounds = text_.getLocalBounds();
	text_.setOrigin(Vector2f(textBounds.left + textBounds.width / 2.0f, textBounds.top + textBounds.height / 2.0f));
	text_.setPosition(Vector2f(posx, posy));
}