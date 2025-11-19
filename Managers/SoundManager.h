#ifndef _SOUNDMANAGER
#define _SOUNDMANAGER
#include <SFML/Audio.hpp>
#include <vector>
#include <fstream>
#include <string>
using namespace sf;

/*
Class pour gérer les effets sonnores à fin qu'il n'y en ait pas trop en mémoire et que tout ceux stoqués en mémoire soient utilisés.
Auteur: Estevan Schmitt
*/
class SoundManager
{
	//effet sonores:
	static inline SoundBuffer selection_; //son joué lorsque l'on clic sur un bouton ou lorsque l'on clic sur un bonbon.
	static inline SoundBuffer destruction_; //son joué lorsque l'on gagne des points (destruction de bonbons).
	static inline SoundBuffer movement_; //son joué lorsque les bonbons bougent.
	//vector de sons pour gérer la destruction des sons inutilisés et le nombres de sounds stockés:
	static inline std::vector<Sound*> sounds_; 
public :
	//constructeur:
	SoundManager();
	//destructeur:
	~SoundManager();
	//méthode pour supprimer les sons inutilisés:
	void clean();
	//méthode pour jouer le son destruction_:
	void playDestruction();
	//méthode pour jouer le son selection_:
	void playSelection();
	//méthode pour jouer le son movement_:
	void playMovement();
	//méthode pour recharger les SoundBuffer(changement de GraphicSet):
	void reload();
};


#endif // !_SOUNDMANAGER
