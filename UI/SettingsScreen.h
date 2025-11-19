#ifndef _SETTINGSSCREEN
#define _SETTINGSSCREEN

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>
#include "Menu.h"
#include "Button.h"
#include <sstream>
#include <fstream>
#include <iostream>
#include <filesystem>
#include <vector>
namespace fs = std::filesystem;
using namespace sf;

/*
Class pour le menu de paramètres
Auteurs: Estevan Schmitt/Louis Invernizzi
*/
class SettingsScreen : public Menu
{
	//boutons:
	Button previousLanguage_; //language précédent
	Button nextLanguage_; //language suivant
	Button previousGraphicSet_;//graphicSet précédent
	Button nextGraphicSet_;//graphicSet suivant
	Button upSound_;//monter le volume
	Button downSound_;//diminuer le volume
	Button titleScreen_;//revenir à l'écran titre
	//affichage:
	Text language_; //affiche la langue choisie
	Text sound_;//affiche le volume
	RectangleShape* icon_;//affiche l'icon du GraphicSet choisi
	Texture backTexture_;//texture du fond
	//gestion:
	int languageNumber_;//entier donnant le language choisi
	int graphicSetNumber_;//entier donnant le graphicSet choisi
	std::string graphicSet_;//Chaine de charactère donnant le nom du graphicSet(pour trouver le chemin vers celui ci)
	float volume_;//flotant donnant le volume
	std::vector<std::string> graphicSetNames_;//liste des noms des graphicSets
	std::string soundBase_;//chaine de charactère de base pour l'affichage du son
public:
	//constructeur, windowSize est la taille de fenetre:
	SettingsScreen(Vector2f windowSize);
	//méthode pour charger les paramètres:
	void load();
	//méthode pour sauvegarder les paramètres:
	void save();
	//méthode avec la boucle globale (tantQue opened_ (champ de Menu)), window est la fenetre:
	void use(RenderWindow& window);
	//méthode pour gérer les intéractions(clic) de l'utilisateur, window est la fenetre:
	void doSomething(RenderWindow& window);
	//méthode pour monter le volume:
	void lowerSound();
	//méthode pour diminuer le volume:
	void upperSound();
	//méthode pour choisir le language précédent:
	void previousLanguage();
	//méthdoe pour choisir le language suivant:
	void nextLanguage();
	//méthode pour choisir le graphicSet précédent:
	void previousGraphicSet();
	//méthode pour choisir le graphicSet suivant:
	void nextGraphicSet();
	//méthode pour dessinner les éléments du menu, window est la fenetre:
	void draw(RenderWindow& window);
	//méthode pour appliquer le choix de langue:
	void setLanguage();
	//méthode pour trouver tout les noms des graphicSet:
	std::vector<std::string> getGraphicSetNames();
	//méthode pour afficher les éléments du menu, window est la fenetre:
	void render(RenderWindow& window);
	//méthode pour vérifier si le dossier de graphicSet est valide:
	bool isGraphicSetValid(const std::string path);
	//méthode pour connaitre le language choisi:
	int calculateLanguageNumber(const std::string path);
	//méthode pour connaitre les langues disponibles:
	std::vector<std::string> getLanguageNames();
};
#endif // !_SETTINGSSCREEN