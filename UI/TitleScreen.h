#ifndef _TITLESCREEN
#define _TITLESCREEN

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>
#include "Menu.h"
#include "Button.h"
#include "SettingsScreen.h"
#include "ScoreboardScreen.h"
#include "../GameLogic/Game.h"
#include <fstream>
#include <iostream>
using namespace sf;

/*
Class pour le menu de l'écran titre
Auteur: Estevan Schmitt
*/
class TitleScreen: public Menu
{
	//boutons:
	Button continue_; //continuer la partie en cours
	Button newGame_; //faire une nouvelle partie
	Button settings_;//aller au menu des paramètres
	Button scoreboard_;//afficher le tableau des scores
	Button quit_;//quitter l'application
	//jeu:
	Game game_;
	//écran de paramètres:
	SettingsScreen settingsScreen_;
	//tableau des Scores:
	ScoreboardScreen scoreboardscreen_;
public:
	//constructeur, windowSize est la taille de la fenetre:
	TitleScreen(Vector2f windowSize);
	//méthode pour appliquer le graphicSet(image de fond):
	void setGraphicSet();
	//méthode avec la boucle globale (tantque l'application est ouverte), window est la fenetre:
	void use(RenderWindow& window);
	//méthode pour gérer les intéractions(clic) de l'utilisateur, window est la fenetre:
	void doSomething(RenderWindow& window);
	//méthode pour adapter les textes au choix de la langue:
	void setLanguage();
	//méthode pour afficher les éléments du menu, window est la fenetre:
	void render(RenderWindow& window);
};
#endif // !_TITLESCREEN



