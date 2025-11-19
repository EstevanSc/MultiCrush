#ifndef _CANDY
#define _CANDY
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>
using namespace sf;
#include <string>
#include"../Managers/TextureManager.h"

/*
Class pour gérer les bonbons 
Auteurs: Estevan Schmitt/Louis Invernizzi
*/
class Candy
{
private:
	//hitbox/support de la texture du bonbon:
	RectangleShape* shape_; //pointeur pour pouvoir gérer les changement de résolution lors d'un changement de texture
	//string pour stocké le nom du graphicSet permetant d'obtenir le chemin du graphicSet pour certains super bonbons;
	std::string graphicSet_;
	//entier donnant le type(la couleur) du bonbon:
	int type_;
	//booléen permettant de savoir si le bonbon vient d'obtenir un pouvoir:
	bool newPower_;
	//entier permiettant de savoir le nombre de fois que le bonbon a été utilisé:
	int used_;
	//TextureManager permettant de gérer les textures de bases des bonbons(selon le type):
	inline static TextureManager textureManager_;
	
public:
	//constructeurn type est le type du bonbon, posx et posy représentent la position du bonbon :
	Candy(int type = 1, float posx = 0.f, float posy=0.f);
	//destructeur:
	~Candy();
	//méthode pour obtenir la position du bonbon le Vector2f renvoyé est la position du bonbon:
	Vector2f getPosition() const { return shape_->getPosition(); };
	//méthode pour obtenir la hitbox du bonbon, le RectangleShape* renvoyé est la hitbox du bonbon:
	RectangleShape* getShape() {return shape_ ;};
	//méthode pour obtenir le type du bonbon, l'entier renvoyé est le type du bonbon:
	int getType() const { return type_; };
	//méthode pour obtenir le pouvoir du bonbon (0 de base si ce n'est pas un super bonbon):
	virtual int getPower() const { return 0; };
	//méthode renvoyant un booléen informant de le si le bonbon vient d'obtenir un pouvoir:
	bool getnewPower() const { return newPower_; };
	//méthode pour bouger le bonbon, newpos est la nouvelle position du bonbon:
	virtual void move(Vector2f newpos);
	//méthode pour dessinner le bonbon, window est la fenetre:
	virtual void draw(RenderWindow& window);
	//méthode renvoyant un booléen pour savoir si la position de la souri est dans la hitbox du bonbon, mousePosView_ est la position de la souri, le booléen renvoyé est true si la souri est sur le bonbon, false sinon:
	bool isIn(Vector2f mousePosView_);
	//méthode pour changer le type du bonbon, type est le nouveau type du bonbon:
	void setType(int type);
	//méthode pour enregister le fait que le bonbon vient d'obtenir un nouveau pouvoir, newPower est le booléen à appliquer à newPower_ (true si le bonbon vient d'obtenir un pouvoir, false sinon):
	void setnewPower(bool newPower);
	//méthode pour faire en sorte que la selection d'un bonbon s'affiche:
	void select() { shape_->setOutlineThickness(1); };
	//méthode pour déselectionner le bonbon:
	void unselect() { shape_->setOutlineThickness(0); };
	//méthode pour initialiser ou changer la valeur de used_, nb est le degré d'utilisation du bonbon(1 si il est complétement utilisé):
	void setUsed(int nb) { used_ = nb; };
	//méthode pour incrémenter used_:
	void use() { if (used_<1) used_++; };
	//méthode pour avoir la valeur de used_, l'entier renvoyé représentre l'utilisation du bonbon (1 si il a complétement été utilisé):
	const int getUsed() const { return used_; };
	//méthode pour obtenir la texture du bonbon, le Texture* renvoyé est un pointeur vers la texture à appliquer à un bonbon de type type_:
	Texture* getTexture() { return (textureManager_.getTexture(type_)); };
	//méthode pour obtenir le graphicSet, la chaine de charactères renvoyée est le nom du graphicSet:
	std::string getGraphicSet() const { return graphicSet_; };
	//méthode pour signaler un changement de graphicSet:
	void resetTexture();
	//méthode pour Changer le graphicSet si besoin:
	void reloadTexture();
};

#endif // !_CANDY
