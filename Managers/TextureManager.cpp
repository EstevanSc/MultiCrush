#include "TextureManager.h"


/*
Class pour gérer les Textures (très utile à fin de charger les textures qu'une seule fois).
Auteur: Estevan Schmitt
*/
TextureManager::TextureManager()
{
	/*
	constructeur de TextureManager
	*/
	//initialisation de loaded_:
	loaded_ = true;
	//recherche du chemin vers les textures:
	std::ifstream settings("Config/Settings.txt");
	std::string graphicSet;
	getline(settings, graphicSet);
	graphicSet.clear();
	getline(settings, graphicSet);
	settings.close();
	//mise en place des textures:
	pourpreTexture_.loadFromFile("Assets/GraphicSet/" + graphicSet + "/Pourpre.png");
	glaceTexture_.loadFromFile("Assets/GraphicSet/" + graphicSet + "/Glace.png");
	ocreTexture_.loadFromFile("Assets/GraphicSet/" + graphicSet + "/Ocre.png");
	emeraudeTexture_.loadFromFile("Assets/GraphicSet/" + graphicSet + "/Emeraude.png");
	nebuleuxTexture_.loadFromFile("Assets/GraphicSet/" + graphicSet + "/Nebuleux.png");
	argenteScintillantTexture_.loadFromFile("Assets/GraphicSet/" + graphicSet + "/Argente_Scintillant.png");
	vulbisTexture_.loadFromFile("Assets/GraphicSet/" + graphicSet + "/Vulbis.png");
	pourpreTexture_.setSmooth(true);
	glaceTexture_.setSmooth(true);
	ocreTexture_.setSmooth(true);
	emeraudeTexture_.setSmooth(true);
	nebuleuxTexture_.setSmooth(true);
	argenteScintillantTexture_.setSmooth(true);
	vulbisTexture_.setSmooth(true);
}

Texture* TextureManager::getTexture(int type)
{
	/*
	méthode pour obtenir la texture correspondant au type
	*/
	//renvoie une texture selon le type:
	switch (type)
	{
	case 0:
		return(&pourpreTexture_);
		break;
	case 1:
		return(&glaceTexture_);
		break;
	case 2:
		return(&ocreTexture_);
		break;
	case 3:
		return(&emeraudeTexture_);
		break;
	case 4:
		return(&nebuleuxTexture_);
		break;
	case 5:
		return(&argenteScintillantTexture_);
		break;
	case 666:
		return(&vulbisTexture_);
		break;
	default:
		return(nullptr);
		break;
	}
}

void TextureManager::reload()
{
	/*
	méthode pour actualiser el TextureManager
	*/
	if(!loaded_)
	{
		//recherche du chemin jusqu'aux textures:
		loaded_ = true;
		std::ifstream settings("Config/Settings.txt");
		std::string graphicSet;
		getline(settings, graphicSet);
		graphicSet.clear();
		getline(settings, graphicSet);
		settings.close();
		//rechargement des textures:
		pourpreTexture_.loadFromFile("Assets/GraphicSet/" + graphicSet + "/Pourpre.png");
		glaceTexture_.loadFromFile("Assets/GraphicSet/" + graphicSet + "/Glace.png");
		ocreTexture_.loadFromFile("Assets/GraphicSet/" + graphicSet + "/Ocre.png");
		emeraudeTexture_.loadFromFile("Assets/GraphicSet/" + graphicSet + "/Emeraude.png");
		nebuleuxTexture_.loadFromFile("Assets/GraphicSet/" + graphicSet + "/Nebuleux.png");
		argenteScintillantTexture_.loadFromFile("Assets/GraphicSet/" + graphicSet + "/Argente_Scintillant.png");
		vulbisTexture_.loadFromFile("Assets/GraphicSet/" + graphicSet + "/Vulbis.png");
		pourpreTexture_.setSmooth(true);
		glaceTexture_.setSmooth(true);
		ocreTexture_.setSmooth(true);
		emeraudeTexture_.setSmooth(true);
		nebuleuxTexture_.setSmooth(true);
		argenteScintillantTexture_.setSmooth(true);
		vulbisTexture_.setSmooth(true);
	}
}


