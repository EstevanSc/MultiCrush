#ifndef _MENU
#define _MENU
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>
#include <string>
#include <vector>
#include <fstream>
#include "Button.h"
#include "../Managers/SoundManager.h"
using namespace sf;

/*
Class pour la gestion de tout les menus
Auteur: Estevan Schmitt
*/
class Menu
{
protected:
	//champ pour les sons:
	Listener globalVolume_; //volume global
	inline static SoundManager soundEffect_; //soundManager pour effet sonore (clic sur boutons), inline static pour garder le meme entre les menus
	Music music_; //musique du menu
	//champ pour l'affichage:
	Text title_; //titre
	inline static Font font_; //police d'écriture pour tout les textes : inline static pour ne la charger qu'une seule fois
	std::vector<Button*> Buttons_; //boutons 
	Vector2f windowSize_; //taille de la fenetre
	Vector2i mousePosWindow_; //position de la souri dans la fenetre initiale
	Vector2f mousePosView_; //position de la souri dans l'application
	Texture texture_; //texture du fond
	RectangleShape* background_; //support pour la texture du fond (pointeur pour pouvoir gérer les changement de résolution lors de changement de fond)
	//champ pour la gestion:
	bool opened_; //booléen donnant l'état du menu (ouvert ou fermé)
public:
	//constructeur, windowSize est la taille de la fenetre, title est la chaine de charactere du titre du menu:
	Menu(Vector2f windowSize, std::string title);
	//méthodes communes à tout les menus, str est la chaine de charactère à appliquer au titre:
	void setTitle(std::string str); //méthode pour mettre le titre du menu
	void unselectAll();//méthode pour déselectionner tout les boutons
	void closingAnimation(RenderWindow& window);//méthode pour faire une animation de transition lors de la fermeture d'un menu,window est la fenetre
	void openingAnimation(RenderWindow& window);//méthode pour faire une animation de transition lors de l'a fermeture'ouverture d'un menu,window est la fenetre
	//méthodes virtuelles pour tout les héritages:
	virtual void CheckCommand(RenderWindow& window);//méthodepour gérer les évènements, window est la fenetre
	virtual void setGraphicSet();//méthode pour mettre (ou remettre) le GraphicSet
	virtual void setLanguage();//méthode pour adapter les textes à la langue choisie
	virtual void use(RenderWindow& window);//méthode avec la boucle globale (tantque opened_) dans Menu elle n'est composé que du contenu de la boucle pour pouvoir etre appellé dans les méthodes use des menus, window est la fenetre
	virtual void doSomething(RenderWindow& window);//méthodes pour gérer les interactions de l'utilisateur(clic, entrées clavier...), window est la fenetre
	virtual void render(RenderWindow& window);//méthode pour afficher le menu,window est la fenetre
};
#endif // !_MENU