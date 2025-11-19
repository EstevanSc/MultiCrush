#include "SoundManager.h"

/*
Class pour gérer les effets sonnores à fin qu'il n'y en ait pas trop en mémoire et que tout ceux stoqués en mémoire soient utilisés.
Auteur: Estevan Schmitt
*/
SoundManager::SoundManager()
{
	/*
	constructeur de SoundManager
	*/
	//recherche du chemin pour accèder aux buffers:
	std::ifstream settings("Config/Settings.txt");
	std::string graphicSet;
	getline(settings, graphicSet);
	graphicSet.clear();
	getline(settings, graphicSet);
	std::string path="Assets/GraphicSet/"+graphicSet+"/Sounds/";
	settings.close();
	//initialisation des buffers:
	selection_.loadFromFile(path + "PickSound.wav");
	destruction_.loadFromFile(path + "DestructionSound.wav");
	movement_.loadFromFile(path + "SwapSound.wav");
}

SoundManager::~SoundManager()
{
	/*
	destructeur de SoundManager
	*/
	// suppression des sons:
	while(sounds_.size()>0)
	{
		for (int i = 0; i < sounds_.size(); i++)
		{
			if (sounds_[i] != nullptr && sounds_[i]->getStatus() != Sound::Status::Playing) {
				delete sounds_[i];
				sounds_[i] = nullptr;
			}
		}
		if (sounds_[sounds_.size() - 1] == nullptr) {
			sounds_.pop_back();
		}
	}
}

void SoundManager::clean()
{
	/*
	méthode pour enlever les  sons non utilisés
	*/
	//found est un booléen servant à savoir si on a trouvé un son inutilisé:
	bool found;
	do{
		found = false; //initaialisation
		for (int i = 0; i < sounds_.size(); i++) {
			//mise en place de pointeurs null à la place des sons non utilisés:
			if (sounds_[i] != nullptr && sounds_[i]->getStatus() != Sound::Status::Playing) {
				delete sounds_[i];
				sounds_[i] = nullptr;
			}
			//suppression des pointeurs null:
			if (sounds_[i] == nullptr) { 
				found = true;
				if (i > 0) {
					sounds_[i - 1] = sounds_[i]; 
				}
			}
		}
		if (found) {
			sounds_.pop_back(); //enleve un de taille(pour le pointeur null supprimé)
		}
	} while (found);//on cherche jusqu'a ne plus trouver de son inutilisé
}

void SoundManager::playDestruction()
{
	/*
	méthode pour jouer le son de la destruction
	*/
	//netoyage pour ne pas garder les buffers non utilisés:
	clean();
	//utilisation du son mouvement si possible:
	if(sounds_.size()<250)//limitation du nombre de sons en mémoire
	{
		Sound* destruction = new Sound(destruction_);
		destruction->play();
		sounds_.push_back(destruction);
	}
}

void SoundManager::playSelection()
{
	/*
	méthode pour jouer le son de la selection
	*/
	//netoyage pour ne pas garder les buffers non utilisés:
	clean();
	//utilisation du son mouvement si possible:
	if (sounds_.size() < 250)//limitation du nombre de sons en mémoire
	{
		Sound* selection = new Sound;
		selection->setBuffer(selection_);
		selection->play();
		sounds_.push_back(selection);
	}
}

void SoundManager::playMovement()
{
	/*
	méthode pour jouer le son du mouvement
	*/
	//netoyage pour ne pas garder les buffers non utilisés:
	clean();
	//utilisation du son mouvement si possible:
	if (sounds_.size() < 250) //limitation du nombre de sons en mémoire
	{
		Sound* movement = new Sound(movement_);
		movement->play();
		sounds_.push_back(movement);
	}
}

void SoundManager::reload()
{
	/*
	méthode pour actualiser les sons (selon le graphic
	*/
	//rechargement des effets sonores:
	std::ifstream settings("Config/Settings.txt");
	std::string graphicSet;
	getline(settings, graphicSet);
	graphicSet.clear();
	getline(settings, graphicSet);
	std::string path = "Assets/GraphicSet/" + graphicSet + "/Sounds/";
	selection_.loadFromFile(path + "PickSound.wav");
	destruction_.loadFromFile(path + "DestructionSound.wav");
	movement_.loadFromFile(path + "SwapSound.wav");
	settings.close();
}