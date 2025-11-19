#ifndef _TEXTUREMANAGER
#define _TEXTUREMANAGER
#include <SFML/Graphics.hpp>
#include <vector>
#include <fstream>
#include <string>
using namespace sf;

/*
Class pour gérer les Textures (très utile à fin de charger les textures qu'une seule fois).
Auteur: Estevan Schmitt
*/
class TextureManager
{
	//booléen pour vérifier si les textures ont déja étés chargées:
	bool loaded_;
	//texture des bonbons: 
	Texture pourpreTexture_;
	Texture glaceTexture_;
	Texture ocreTexture_;
	Texture nebuleuxTexture_;
	Texture emeraudeTexture_;
	Texture argenteScintillantTexture_;
	Texture vulbisTexture_; //Disco
public:
	//constructeur:
	TextureManager();
	//méthode pour obtenir un pointeur vers la texture, type est le type du bonbon pour lequel on veut connaitre la texture à appliquer:
	Texture* getTexture(int type);
	//méthode pour recharger les texture (et donc le graphicSet):
	void reload();
	//méthode pour changer la valeur de loaded(changement de textures): 
	void reset() {loaded_ = false;};
};

#endif // !_TEXTUREMANAGER
