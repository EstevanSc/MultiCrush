#ifndef _GAME
#define _GAME
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>
#include "../Managers/SoundManager.h"
#include "Grid.h"
#include "../UI/GameOverScreen.h"
#include "../UI/Button.h"
#include <sstream>
#include <fstream>
#include <string>
using namespace sf;

/*
Class pour la gestion du jeu.
Auteurs: Estevan Schmitt/Louis Invernizzi
*/
class Game 
{
	//champ pour le son:
	Listener globalVolume_; //volume global.
	Music music_; //music en jeu.
	SoundManager soundEffect_; //SoundManager pour les effets sonores.
	//champs pour l'affichage:
	Text title_; //titre du jeu.
	Font font_; //police pour les textes.
	Button titlescreen_; //bouton pour revenir à l'écran titre.
	Text score_; //texte donnant le score.
	Text mouvements_; //texte donnant le nombre de coups restants.
	std::string scoretext_;//string pour mettre le Text score_.
	std::string movetext_;// string pour mettre le Text mouvements_.
	std::string graphicSet_;// string pour trouver le graphicSet
	Grid grid_; //Grid pour la grille(affichage et gestion des bonbons).
	Texture texture_; //texture du fond.
	Texture gridTexture_;//texture de la grille.
	RectangleShape background_;//support pour la texture de fond.
	RectangleShape gridBackground_;//support pour la texture de grille.
	GameOverScreen gameOver_;//ecran de fin de jeu.
	//champs pour la gestion du jeu:
	bool playing_;//booléen représentant si la partie est en cours ou non.
	Vector2i mousePosWindow_; //position de la souri dans la fenetre.
	Vector2f mousePosView_;//position de la fenetre dans la view.
	int posx1_;//ligne du premier bonbon choisi.
	int posy1_;//colonne du premier bonbon choisi.
	int posx2_;//ligne du deuxieme bonbon choisi.
	int posy2_;//colonne du deuxieme bonbon choisi.
	int nbSelected_;//nombre de bonbons choisis.
	int shampoing_;//champ pour les points(score).
	int coup_;//entier pour le nombre de coups restants.

public:
	//constructeur, windowSize est la taille de la fenetre:
	Game(Vector2f windowSize);
	//méthode de boucle globale: tant que le jeu et ouvert puis fin (initialisation de la partie lancement et fin),window est la fenetre: 
	void play(RenderWindow& window);
	//méthode pour redémarer la partie en cours,window est la fenetre:
	void reset(RenderWindow& window);
	//méthode pour afficher le jeu,window est la fenetre:
	void render(RenderWindow& window);
	//méthode pour gérer les événements,window est la fenetre:
	void CheckCommand(RenderWindow& window);
	//méthode pour gérer les intéractions(clics) de l'utilisateur,window est la fenetre:
	void doSomething(RenderWindow& window);
	//méthode renvoyant les indices dans la grille du bonbon cliqué, renvoi un Vector2i représentant les indices du bonbon:
	Vector2i clickedCandy();
	//méthode renvoyant un booléen permétant de dire si un coup est possible ou non, renvoi un booléen true si le coup est possible, false sinon:
	bool coupPossible();
	//méthode renvoyant un booléen permétant de dire si les deux bonbons sélectionnés peuvent interagir entre eux,  renvoi un booléen true si l'interaction est possible, false sinon:
	bool interactionPossible();
	//méthode pour changer le texte en fonction de la langue:
	void setLanguage();
	//méthode pour pour mettre le graphicSet en place:
	void setGraphics();
	//méthode pour sauvegarder la partie en cours:
	void save() const;
	//méthode pour charger la partie sauvegardée:
	void load();
	//méthode pour les animations d'échange de bonbons, posx et posy sont les indices du bonbon à bouger, newpos est la position à laquelle on veut l'amener et window est la fenetre:
	void animation(int posx, int posy, Vector2f newpos,RenderWindow& window);
	//méthode pour les animations de suppression de bonbons(création de bonbons à bouger), window est la fenetre:
	void refreshanimation(RenderWindow& window);
	//méthode pour gérer les détection et suppression de combinaisons, window est la fenetre:
	void refreshGame(RenderWindow& window);
	//méthode pour la transition lorsque le jeu se ferme, window est la fenetre:
	void closingAnimation(RenderWindow& window);
	//méthode pour la transition lors de l'ouverture du jeu, window est la fenetre:
	void openingAnimation(RenderWindow& window);
};

#endif // !_GAME
