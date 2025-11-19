#ifndef _BUTTON
#define _BUTTON
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>
#include <string>
#include <iostream>
#include <fstream>
using namespace sf;

/*
Cette class sert à créer des boutons. Ils doivent être sélectionnables et clicable par l'utilisateur.
Auteur: Estevan Schmitt
*/
class Button
{
	inline static Font font_; //police d'écriture pour le texte du bouton
	RectangleShape rectangle_; //hitbox du bouton
	Text text_; //texte du bouton
public:
	//constructeur,posx,posy représentent les position sur les axes x et y du bouton, text est la chaine de charactère du Text du bouton, xsize et ysize sont les largeur et longueur du bouton : 
	Button(float posx=0.f, float posy=0.f, std::string text="", float xsize = 0.f, float ysize = 0.f);
	//méthode renvoyant un booléen selon si le bouton est en jaune(sélectionné ou non), si le text est jaune le booléen est true sinon false:
	bool isSelected() const { return (text_.getFillColor() == Color::Yellow); };
	//méthode pour sélectionner un bouton (met sa couleur en jaune) :
	void select();
	//méthode pour remettre la couleur d'un bouton en blanc(non sélectionné): 
	void unselect();
	//méthode pour dessinner le bouton, window est la fenetre, window est la fenetre:
	void draw(RenderWindow& window);
	//méthode pour vérifier si la position de la souri est dans la hitbox du bouton ou non,mousePosView_ est la position de la souri, le booléen renvoyé est true si la position de la souri est sur le bouton, false sinon:
	bool isIn(Vector2f mousePosView_);
	//méthode pour changer le texte d'un bouton, text est la chaine de charactère à mettre dans le Text du bouton, text est la chaine de charactere a appliquer au text du bouton :
	void setText(std::string text);
	//méthode pour changer la couleur du texte de la couleur, c est la couleur à appliquer:
	void setTextColor(Color c) { text_.setFillColor(c); };
};
#endif // !_BUTTON