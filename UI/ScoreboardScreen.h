#ifndef _SCOREBOARD
#define _SCOREBOARD
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>
#include "Menu.h"
#include "Button.h"
#include <vector>
#include<sstream>
#include<fstream>
#include <iostream>

/*
Structure pour stocker les scores 
*/
struct FinalScore //nomée FinalScore car c'est le score finale d'une partie et non celui d'une partie en cours
{
	std::string playerName; //nom Du joueur 
	unsigned int score; //score
};

/*
Class pour le Menu de Tableau Des Scores
Auteur: Estevan Schmitt
*/
class ScoreboardScreen : public Menu
{
	//vector contenant les scores:
	std::vector<FinalScore> scores_; 
	//vector contenant les textes pour l'affichage:
	std::vector<Text*> board_;
	//bouton pour revenir à l'écran titre:
	Button titleScreen_;
public:
	//constructeur, windowSize est la taille de la fenetre:
	ScoreboardScreen(Vector2f windowSize);
	//destructeur (utile car on alloue dynamiquement la mémoire dans les vectors):
	~ScoreboardScreen();
	//méthode avec la boucle globale (tantque opened_ (champ de Menu) ), window est la fenetre:
	void use(RenderWindow& window);
	//méthode pour actualiser les scores:
	void refresh();
	//méthode pour dessiner les scores le titre et le bouton, window est la fenetre:
	void draw(RenderWindow& window);
	//méthode pour gérer les intéractions de l'utilisateur (ici: clic sur bouton),window est la fenetre:
	void doSomething(RenderWindow& window);
	//méthode pour afficher le scoreboardScreen, window est la fenetre:
	void render(RenderWindow& window);
	//méthode pour adapter les textes à la langue choisie:
	void setLanguage();
	//méthode pour mettre (ou remettre) le graphicSet ici le fond:
	void setGraphicSet();
};
#endif // !_SCOREBOARD