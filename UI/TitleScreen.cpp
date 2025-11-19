#include "TitleScreen.h"

using namespace sf;
/*
Class pour le menu de l'écran titre
Auteur: Estevan Schmitt
*/
TitleScreen::TitleScreen(Vector2f windowSize) :
	Menu(windowSize, "Multi Crush"), //initialisation des boutons:
	continue_(windowSize.x * 0.5f, windowSize.y * 0.35f, "Continue", windowSize.x*0.20f, windowSize.y * 0.08f),
	newGame_(windowSize.x * 0.5f, windowSize.y * 0.48f, "New Game", windowSize.x*0.20f, windowSize.y * 0.08f),
	settings_(windowSize.x * 0.5f, windowSize.y * 0.61f, "Settings", windowSize.x*0.20f, windowSize.y * 0.08f),
	scoreboard_(windowSize.x * 0.5f, windowSize.y * 0.74f, "Scoreboard", windowSize.x*0.20f, windowSize.y * 0.08f),
	quit_(windowSize.x * 0.5f, windowSize.y * 0.87f, "Quit", windowSize.x*0.20f, windowSize.y * 0.08f),
	game_(windowSize_),
	settingsScreen_(windowSize_),
	scoreboardscreen_(windowSize_)
{
	/*
	constructeur de TitleScreen
	windowSize est la taille de la fenetre
	*/
	//mise en place des boutons dans Menu:
	Buttons_.push_back(&continue_);
	Buttons_.push_back(&newGame_);
	Buttons_.push_back(&settings_);
	Buttons_.push_back(&scoreboard_);
	Buttons_.push_back(&quit_);
	
}

void TitleScreen::setGraphicSet()
{
	/*
	méthode pour mettre ou actualiser le graphicSet
	*/
	//actualisation du graphicSet:
	std::string path;
	std::ifstream graphics("Config/Settings.txt");
	getline(graphics, path);
	path.clear();
	getline(graphics, path);
	graphics.close();
	texture_.loadFromFile("Assets/GraphicSet/" + path + "/Backgrounds/" + "TitleScreen.jpg");
	texture_.setSmooth(true);
	background_->setTexture(&texture_);
	//actualisation de la musique:
	if (music_.getStatus()!=Music::Playing)
	{
		music_.openFromFile("Assets/GraphicSet/" + path + "/Musics/" + "TitleScreen.mp3");
		std::cout << "Assets/GraphicSet/" + path + "/Musics/" + "TitleScreen.mp3" << std::endl;
	}
}

void TitleScreen::use(RenderWindow& window) {
	/*
	méthode principale contenant la boucle globale(tantque la fenetre est ouverte)
	window est la fenetre
	*/
	//initialisation ou rafraichissement du son, du graphicSet et de la langue:
	std::string path;
	std::ifstream graphics("Config/Settings.txt");
	getline(graphics, path);
	float vol;
	path.clear();
	getline(graphics, path);
	graphics >> vol;
	graphics.close();
	globalVolume_.setGlobalVolume(vol);
	setGraphicSet(); 
	music_.play();
	openingAnimation(window);
	//boucle globale (tant que la fenetre et l'application est ouvertes):
	while (opened_ && window.isOpen()) { 
		//vérification de si une partie est en cours (pour griser ou non le bouton):
		std::ifstream gameSave("Config/GameSave.txt");
		gameSave.seekg(0, std::ios::end);
		if (gameSave.tellg() == 0) {
			continue_.setTextColor(Color(123, 123, 123));
		}
		else {
			if (continue_.isSelected()) {
				continue_.setTextColor(Color::Yellow);
			}
			else
			{
				continue_.setTextColor(Color::White);
			}
		}
		gameSave.close();
		//gestion des évènements et affichage:
		Menu::use(window);
		window.display();
	}
	//fermeture complète:
	closingAnimation(window); 
	music_.stop();
}



void TitleScreen::doSomething(RenderWindow& window)
{
	/*
	gestion des intéractions(clic)
	Les 4 premiers boutons ouvre respectivement la partie en cours, une nouvelle partie, le setttingsScreen et le scoreBoardScreen si cela est possible.
	lors de cest ouvertures la musique s'arete. Apres ces ouvertures une animations de transition d'ouverture est faite et la musique reprend
	chaque bouton produit un effet sonore et une animation de transition de fermeture.
	*/
	//bouton continue:
	if (continue_.isIn(mousePosView_)) {
		soundEffect_.playSelection(); //effet sonore
		std::ifstream gameSave("Config/GameSave.txt");
		gameSave.seekg(0, std::ios::end);
		if (gameSave.tellg() != 0) { //on vérifie si une partie est en cours
			music_.stop();
			game_.load();
			closingAnimation(window);
			game_.play(window);
			music_.play();
			openingAnimation(window);
		}
		gameSave.close();
	}
	//bouton newGame_:
	else if (newGame_.isIn(mousePosView_)) {
		soundEffect_.playSelection();
		music_.stop();
		game_.reset(window);
		closingAnimation(window);
		game_.play(window);
		music_.play();
		openingAnimation(window);
	}
	//bouton settings_:
	else if (settings_.isIn(mousePosView_)) {
		soundEffect_.playSelection();
		music_.stop();
		closingAnimation(window);
		settingsScreen_.use(window);

		setGraphicSet();
		music_.play();
		openingAnimation(window);
	}
	//bouton scoreboard_:
	else if (scoreboard_.isIn(mousePosView_)) {
		soundEffect_.playSelection();
		music_.stop();
		closingAnimation(window);
		scoreboardscreen_.use(window);
		music_.play();
		openingAnimation(window);
	}
	//bouton quit_:
	else if (quit_.isIn(mousePosView_)) {
		soundEffect_.playSelection();
		opened_ = false; //quitte l'application, l'animation de transition est faite à la fermeture complète a fin de gérer toutes les fermetures.
	}
}

void TitleScreen::setLanguage()
{
	/*
	adaptation des textes à la langue choisie
	*/
	//prends la valeur de language_:
	std::string language_;
	std::ifstream language("Config/Settings.txt");
	getline(language, language_);
	language.close();
	//adapte les textes au langage grace à "Config/Languages/" + language_ + "/TitleScreen.txt":
	std::ifstream ifs("Config/Languages/" + language_ + "/TitleScreen.txt");
	std::string text;
	getline(ifs, text);
	continue_.setText(text);
	text.clear();
	getline(ifs, text);
	newGame_.setText(text);
	text.clear();
	getline(ifs, text);
	settings_.setText(text);
	text.clear();
	getline(ifs, text);
	scoreboard_.setText(text);
	text.clear();
	getline(ifs, text);
	quit_.setText(text);
	text.clear();
	getline(ifs, text);
	ifs.close();
}

void TitleScreen::render(RenderWindow& window)
{
	/*
	affichage du menu de l'écran titre
	*/
	window.clear();//vider la fenetre
	Menu::render(window);
}
