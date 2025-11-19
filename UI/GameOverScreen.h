#ifndef _GAMEOVERSCREEN
#define _GAMEOVERSCREEN
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>
#include <sstream>
#include <list>
#include "Menu.h"
#include "Button.h"
#include "ScoreboardScreen.h"
#include <fstream>
#include <iostream>
using namespace sf;

/*
Class pour afficher l'écran de fin de jeu.
Auteur: Estevan Schmitt
*/
class GameOverScreen :public Menu //hérite de menu pour avoir les méthodes et champs.
{
	FinalScore newScore_; //struct définie dans le scoreboard permettant de stocker le score de la partie.
	Text score_; //texte pour afficher le score de la partie.
	Text playerName_; //texte rentré ou non par l'utilisateur pour dire qui a joué.
	Button titleScreen_; //bouton pour revenir à l'écran titre.
public:
	//constructeur, windowSize est la taille de la fenetre, score est le score:
	GameOverScreen(Vector2f windowSize);
	//méthode pour gérer les évènements, window est le fenetre:
	void CheckCommand(RenderWindow& window);
	//méthode avec la boucle globale(tant que le menu de fin est ouvert), window est la fenetre:
	void use(RenderWindow& window);
	//méthode pour gérer les clics et intérations (entrées clavier) de l'utilisateur, window est la fenetre:
	void doSomething(RenderWindow& window);
	//méthode pour sauvegarder le score final:
	void save();
	//méthode pour afficher le menu de fin, window est la fenetre:
	void render(RenderWindow& window);
	//méthode pour mettre l'image de fond:
	void setBackground();//on utilise setBackground et non setGraphicSet car on a besoin de mettre le fond et la musique qu'une seule fois.
	//méthode pour trier le scoreboard avant de le sauvegarder, scoreboard est une tableau de score(FinalScore est une structure définie dans ScoreboardScreen) représentant les 10 meilleurs scores:
	void sortScoreboard(std::vector<FinalScore>& scoreboard);
	//méthode pour mettre à jour le gameOverScreen, window est la fenetre, finalScore est le score de fin de partie:
	void update(RenderWindow& window,unsigned int finalScore);
};
#endif // !_GAMEOVERSCREEN