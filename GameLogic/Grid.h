#ifndef _GRID
#define _GRID
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
using namespace sf;
#include "../Candies/Candy.h"
#include <vector>
#include <fstream>
#include "../Candies/Disco.h"
#include "../Candies/Pack.h"
#include "../Candies/VerticalScratch.h"
#include "../Candies/HorizontalScratch.h"

/*
Class pour gérer la grille de bonbon
Auteurs: Estevan Schmitt/Louis Invernizzi
*/
class Grid
{
	std::vector<std::vector<Candy*>> candies_; //vector dynamique de Candy* (grille)
	unsigned int multiplicator_; //entier permettant de gérer l'incrémentation de points
	Vector2f windowSize_; //taille de la fenêtre pour l'affichage.
public:
	//constructeur, windowSize est la taille de la fenetre:
	Grid(Vector2f windowSize);
	//destructeur (utile car allocation dynamique dans candies_.
	~Grid();
	//méthode pour supprimer la grille:
	void reset();
	//méthode pour dessinner la grille, window est la fenetre:
	void draw(RenderWindow& window);
	//méthode pour enlever les super bonbons (utiles lors de l'initialisation de la partie):
	void resetPower();
	//méthode pour supprimer un bonbon et replacer les bonbons concernés, x et y sont les indices dans la grille du bonbon à supprimer:
	void deleteCandy(int x, int y);
	//méthode pour vérifier si un bonbon est cliqué, mousePosView est la position de la souri:
	bool checkIfClicked(Vector2f mousePosView);
	//méthode donnant les coordonnées du bonbon pointé par la souris dans candies_, mousePosView est la position de la souri:
	Vector2i getCandyPos(Vector2f mousePosView);
	//méthode pour vérifier si une combinaison est possible en échangeant 2 bonbons aux coordonnées posx1,posy1 et posx2,posy2, le booléen renvoyer est true si l'échange forme une combinaison, false sinon:
	bool checkCombinaison(int posx1,int posy1,int posx2,int posy2);
	//méthode pour vérifier si le bonbon aux coordonnées posx posy est dans une combinaison horizontale, type est le type du bonbon, posx et posy sont ses indices dans la grille, le booléen renvoyé est true si le bonbon est dans une combinaison horizontale, false sinon:
	bool checkLine(int type, int posx, int posy);
	//méthode pour vérifier si le bonbon aux coordonnées posx posy est dans une combinaison verticale, type est le type du bonbon, posx et posy sont ses indices dans la grille, le booléen renvoyé est true si le bonbon est dans une combinaison verticale, false sinon:
	bool checkCol(int type, int posx, int posy);
	//méthode pour échanger 2 bonbons dans candies, on retourne un entier représentant le type du bonbon échangé avec une Disco(super bonbon) pour activer ensuite son pouvoir le cas échéant,posx1,posy1,posx2,posy2 sont leurs indices dans candies:
	int swapCandies(int posx1, int posy1, int posx2, int posy2);
	//méthode gérant la détection et destruction des combinaisons (donc aussi l'activation des pouvoir), bombo est un booléen représentant si ce n'est pas la premier fois qu'on fait le rafraichissement (true), false si c'est la première fois, posx1,posy1,posx2,posy2 sont les indices des bonbons qui viennent d'etre échangés (pour placement des super bonbons):
	int refresh(bool combo = false, int posx1 = 0, int posy1 = 0, int posx2 = 0, int posy2 = 0); //l'entier en sorti est le nombre de points gagnés.
	//méthode pour vérifier si il n y a plus de coup possible, le booléen renvoyé est true si aucun coup est possible, false sinon:
	bool isDeadEnd();
	//méthode pour mélanger la grille lorsqu'il n'y a plus de coup possible:
	void randomize();
	//méthode pour sélectionner un bonbon, posx et posy sont les indices du bonbon à sélectionner:
	void select(int posx, int posy) { candies_[posx][posy]->select(); };
	//méthode pour désélectionner un bonbon, posx et posy sont le indices du bonbon à sélectionner:
	void unselect(int posx, int posy) { candies_[posx][posy]->unselect(); };
	//méthode pour avoir la position d'un bonbon de coordonnées destx desty, le Vector2f renvoyé est la position du bonbon:
	Vector2f getCandyPos(int destx, int desty) { return candies_[destx][desty]->getPosition(); };
	//méthode pour connaitre le pouvoir d'un bonbon de coordonnées destx desty, l'entier erenvoyé représente le pouvoir du bonbon:
	int getCandyPower(int destx, int desty) { return candies_[destx][desty]->getPower(); };
	//méthode pour bouger un bonbon, i et j sont les indices du bonbon à bouger, newpos est sa nouvelle position:
	void moveCandy(int i, int j, Vector2f newpos) { candies_[i][j]->move(newpos); };
	//méthode pour activer le pouvoir du bonbon *candies_[x][y],x et y sont les indices du bonbon, l'entier renvoyé représente le nombre de points gagnés :
	int activatePower(int x, int y);
	//méthode pour vérifier si le bonbon en position posx posy doit devenir une Disco, posx et posy sont les position du bonbon, le vecteur de sortie représente les indices du bonbon à transformer (-1 s'il n y en a pas):
	std::vector<int> checkBomb(int posx, int posy);
	//méthode pour vérifier si le bonbon en position posx posy doit devenir un Pack(sachet), posx et posy sont les position du bonbon, le vecteur de sortie représente les indices du bonbon à transformer (-1 s'il n y en a pas):
	std::vector<int> checkPackedUp(int posx, int posy);
	//méthode pour vérifier si le bonbon en position posx posy doit devenir un bonbon rayé vertical (car étant dans une ligne de 4), posx et posy sont les position du bonbon, le vecteur de sortie représente les indices du bonbon à transformer (-1 s'il n y en a pas):
	std::vector<int> check4line(bool combo, int posx, int posy, int posx1, int posy1, int posx2, int posy2);
	//méthode pour vérifier si le bonbon en position posx posy doit devenir un bonbon rayé horizontal (car étant dans une colonne de 4), posx et posy sont les position du bonbon, le vecteur de sortie représente les indices du bonbon à transformer (-1 s'il n y en a pas):
	std::vector<int> check4Column(bool combo, int posx, int posy, int posx1, int posy1, int posx2, int posy2);
	//méthode pour affecter un pouvoir à un bonbon, power est un entier représentant le pouvoir à mettre, i et j sont les indices du bonbon:
	void setPower(int power, int i, int j);
	//méthode pour faire une interaction (comptant comme un coup) entre 2 super bonbons, posx1,posy1,posx2 et posy2 sont les indices des bonbons que l'on veut faire intéragir entre eux:
	int interaction(int posx1, int posy1, int posx2, int posy2);
	//méthode pour remettre le multiplicator_ à 10 (valeur initiale):
	void resterMultiplicator() { multiplicator_ = 10; };
	//méthode pour sauvegarder la grille, of est le fichier de sauvegarde:
	void save(std::ofstream& of) const;
	//méthode pour charger la grille de la partie en cours, ifs le fichier de sauvegarde:
	void load(std::ifstream& ifs);
	//méthode pour recharger les textures (lors du changement de graphicSet notament):
	void reloadTextures();
};
#endif // !_GRID
