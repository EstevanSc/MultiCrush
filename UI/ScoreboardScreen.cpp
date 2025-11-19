#include "ScoreboardScreen.h"

/*
Class pour le Menu de Tableau Des Scores
Auteur: Estevan Schmitt
*/
ScoreboardScreen::ScoreboardScreen(Vector2f windowSize): Menu(windowSize,"Scoreboard"), //initialison du bouton:
titleScreen_(windowSize.x * 0.5f, windowSize.y * 0.87f, "Back", windowSize.x * 0.20f, windowSize.y * 0.08f)
{
	/*
	constructeur de ScoreboardScreen
	windowSize est la taille de la phrase 
	*/
	//mettre le bouton titleScreen_ dans Buttons:
	Buttons_.push_back(&titleScreen_);
}

ScoreboardScreen::~ScoreboardScreen()
{
	/*
	destructeur de ScoreboardScreen
	*/
	//suppression du tableau des scores:
	for (int i = 0; i < board_.size(); i++)
	{
		delete board_[i];
	}
}

void ScoreboardScreen::use(RenderWindow& window)
{
	/*
	boucle globale (gestion des intéractions et affichage)
	window est la fenetre
	*/
	//rafraichissement du tableau des scores:
	refresh();
	//recherche du chemin vers le graphicSet et initialisation du volume:
	float vol;
	std::string path;
	std::ifstream graphics("Config/Settings.txt");
	getline(graphics, path);
	path.clear();
	getline(graphics, path);
	graphics >> vol;
	graphics.close();
	globalVolume_.setGlobalVolume(vol);
	//mise en place de la musique:
	if (!music_.openFromFile("Assets/GraphicSet/" + path + "/Musics/" + "ScoreboardScreen.mp3")) {
		std::cout << "erreur musique" << std::endl;
	}
	music_.play();
	setGraphicSet();//mise en place du graphicSet
	setLanguage();//mise en place de langue
	//ouverture:
	opened_ = true;
	openingAnimation(window);//méthode de Menu (animation de transition d'ouverture)
	//boucle globale(tant que la fenetre et le menu sont ouverts):
	while (opened_ && window.isOpen()) {
		Menu::use(window);
		draw(window);
		window.display();
	}
	//fermeture:
	closingAnimation(window); //méthode de Menu (animation de transition de fermeture)
	music_.stop();
}

void ScoreboardScreen::refresh()
{
	/*
	actualisation du scoreboard
	*/
	//suppression de l'ancien tableau des scores:
	for (int i = 0; i < board_.size(); i++)
	{
		delete board_[i];
	}
	board_.clear();
	scores_.clear();
	//chargement du nouveau tableau des scores:
	FinalScore score;
	std::ifstream ifs("Config/scoreboard.txt");
	int nbOfScores;
	ifs >> nbOfScores;
	ifs.ignore();
	for (int i = 0; i < nbOfScores; i++) {
		getline(ifs, score.playerName);
		ifs >> score.score;
		ifs.ignore();
		scores_.push_back(score);
	}
	ifs.close();
	//affichage du nouveau tableau des scores:
	Vector2f pos = Vector2f(windowSize_.x * 0.35f, windowSize_.y * 0.22f);
	for (int i = 0; i < scores_.size(); i++)
	{
		//mise en place des texts:
		std::stringstream ss;
		if (scores_[i].playerName!="")
		{
			ss << i + 1 << ". " << scores_[i].playerName << " - " << scores_[i].score << " Points" << std::endl;
		}
		else { //si le score n'a pas de nom:
			ss << i + 1 << ". " << "NoName" << " - " << scores_[i].score << " Points" << std::endl;
		}
		Text* scorei = new Text();
		scorei->setFont(font_);
		scorei->setCharacterSize(26);
		scorei->setString(ss.str());
		scorei->setOutlineColor(Color(0, 0, 0, 255));
		scorei->setOutlineThickness(2);
		scorei->setPosition(pos);
		board_.push_back(scorei);
		pos = Vector2f((scorei->getPosition().x), scorei->getPosition().y + windowSize_.y * 0.06f);
	}
}

void ScoreboardScreen::draw(RenderWindow& window)
{
	/*
	dessin du menu
	window est la fenetre
	*/
	//dessin des scores:
	for (int i = 0; i < board_.size(); i++)
	{
		window.draw(*board_[i]);
	}
}

void ScoreboardScreen::doSomething(RenderWindow& window)
{
	/*
	gestion des intéractions utilisateur (clic)
	window est la fenetre
	*/
	//retour à l'écran titre:
	if (titleScreen_.isIn(mousePosView_)) {
		soundEffect_.playSelection();
		opened_ = false;
	}
}

void ScoreboardScreen::setLanguage()
{
	/*
	adaptation des textes à la langue
	*/
	//recherche du fichier texte selon la langue:
	std::ifstream lang("Config/Settings.txt");
	std::string language;
	lang >> language;
	lang.close();
	//application des texts du fichier texte:
	std::ifstream texts("Config/Languages/" + language + "/ScoreboardScreen.txt");
	std::string text;
	getline(texts, text);
	setTitle(text);
	text.clear();
	texts >> text;
	titleScreen_.setText(text);
	texts.close();
}

void ScoreboardScreen::setGraphicSet()
{
	/*
	mise en place du graphicSet (ou actualisation)
	*/
	//recherche du chemin pour accéder au GraphicSet:
	std::string path;
	std::ifstream graphics("Config/Settings.txt");
	getline(graphics, path);
	path.clear();
	getline(graphics, path);
	graphics.close();
	//application du graphicSet:
	texture_.loadFromFile("Assets/GraphicSet/" + path + "/Backgrounds/" + "ScoreboardScreen.jpg");
	texture_.setSmooth(true);
	delete background_;//pour actualisation (lors de changement de graphicSet)
	background_ = new RectangleShape(Vector2f(960, 540));//pour gérer les problèmes de changement de résolution
	background_->setTexture(&texture_);
}

void ScoreboardScreen::render(RenderWindow& window)
{
	/*
	affichage du menu
	*/
	window.clear(); //vider la fenetre
	window.draw(*background_);//dessiner le fond
	Menu::render(window);
}