#include "SettingsScreen.h"
#include <vector>

/*
Class pour le menu de paramètres
Auteurs: Estevan Schmitt/Louis Invernizzi
*/
SettingsScreen::SettingsScreen(Vector2f windowSize) :
	/*
	constructeur de SettingsScreen
	*/
	Menu (windowSize, "Settings"), //initialisation des boutons:
	previousLanguage_(windowSize.x * 0.3f, windowSize.y * 0.36f, "<", windowSize.x * 0.08f, windowSize.y * 0.08f),
	nextLanguage_(windowSize.x * 0.7f, windowSize.y * 0.36f, ">", windowSize.x * 0.08f, windowSize.y * 0.08f),
	previousGraphicSet_(windowSize.x * 0.3f, windowSize.y * 0.53f, "<", windowSize.x * 0.08f, windowSize.y * 0.08f),
	nextGraphicSet_(windowSize.x * 0.7f, windowSize.y * 0.53f, ">", windowSize.x * 0.08f, windowSize.y * 0.08f),
	upSound_(windowSize.x * 0.7f, windowSize.y * 0.70f, ">", windowSize.x * 0.08f, windowSize.y * 0.08f),
	downSound_(windowSize.x * 0.3f, windowSize.y * 0.70f, "<", windowSize.x * 0.08f, windowSize.y * 0.08f),
	titleScreen_(windowSize.x * 0.5f, windowSize.y * 0.87f, "Back", windowSize.x * 0.20f, windowSize.y * 0.08f),
	graphicSetNumber_(0),volume_(50)
{
	/*
	constructeur de SettingsScreen
	*/
	//mises en places des boutons dans Buttons (champ de Menu):
	Buttons_.push_back(&previousLanguage_);
	Buttons_.push_back(&nextLanguage_);
	Buttons_.push_back(&previousGraphicSet_);
	Buttons_.push_back(&nextGraphicSet_);
	Buttons_.push_back(&upSound_);
	Buttons_.push_back(&downSound_);
	Buttons_.push_back(&titleScreen_);
	//mise en place du texte représentant la langue: 
	language_.setFont(font_);
	language_.setCharacterSize(24);
	language_.setOutlineColor(Color(0, 0, 0, 255));
	language_.setOutlineThickness(3);
	std::ifstream settings("Config/Settings.txt");
	std::string str;
	settings >> str;
	languageNumber_ = calculateLanguageNumber(str); //calcul de languageNumber_
	language_.setString(str);
	sf::FloatRect bounds = language_.getLocalBounds();
	language_.setOrigin(Vector2f(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f));
	language_.setPosition(Vector2f(windowSize_.x * 0.5f, windowSize_.y * 0.36f));
	str.clear();
	settings.close();
	//initialisation de l'icon du graphicSet:
	icon_ = new RectangleShape(Vector2f(80.f, 80.f));
}

void SettingsScreen::load()
{
	/*
	méthode pour charger le menu de paramètres
	*/
	//ouverture des parametres:
	std::ifstream settings("Config/Settings.txt");
	std::string str;
	settings >> str;
	//initialisation de la langue:
	language_.setString(str);
	language_.setOrigin(Vector2f(language_.getLocalBounds().left + language_.getLocalBounds().width / 2.0f, language_.getLocalBounds().top + language_.getLocalBounds().height / 2.0f));
	language_.setPosition(Vector2f(windowSize_.x * 0.5f, windowSize_.y * 0.36f));
	str.clear();
	settings.ignore();
	//initialisation du graphicSet_:
	getline(settings, graphicSet_);
	//calcul de graphicSetNumber_:
	graphicSetNumber_ = 0;
	std::vector<std::string> names = getGraphicSetNames();
	for (size_t i = 0; i < names.size(); i++) {
		if (names[i] == graphicSet_) {
			graphicSetNumber_ = (int)i;
		}
	}
	//chargement de l'icon:
	texture_.loadFromFile("Assets/GraphicSet/"+ graphicSet_ + "/icon.png");
	delete icon_; //pour actualisation 
	icon_ = new RectangleShape(Vector2f(80, 80)); //pointeur pour éviter les problèmes de changement de résolution
	icon_->setTexture(&texture_);
	icon_->setOrigin(Vector2f(icon_->getLocalBounds().width / 2, icon_->getLocalBounds().height / 2));
	icon_->setPosition(Vector2f(windowSize_.x * 0.5f, windowSize_.y * 0.53f));
	texture_.setSmooth(true);
	//chargement du fond
	backTexture_.loadFromFile("Assets/GraphicSet/" + graphicSet_ + "/Backgrounds/SettingsScreen.jpg");
	backTexture_.setSmooth(true);
	delete background_;//pour actualisation 
	background_ = new RectangleShape(Vector2f(980, 540));//pointeur pour éviter les problèmes de changement de résolution
	background_->setTexture(&backTexture_);
	//chargement et application du volume_:
	settings >> volume_;
	sound_.setFont(font_);
	sound_.setCharacterSize(24);
	sound_.setOutlineColor(Color(0, 0, 0, 255));
	sound_.setOutlineThickness(3);
	globalVolume_.setGlobalVolume(volume_);
	//affichage du volume_:
	std::stringstream ss;
	ss << soundBase_ << volume_ << "%";
	sound_.setString(ss.str());
	sound_.setOrigin(Vector2f(sound_.getLocalBounds().left + sound_.getLocalBounds().width / 2.0f, sound_.getLocalBounds().top + sound_.getLocalBounds().height / 2.0f));
	sound_.setPosition(Vector2f(windowSize_.x * 0.5f, windowSize_.y * 0.7f));
	settings.close();
}

void SettingsScreen::save()
{
	/*
	méthode pour sauvegarder les paramètres
	*/
	//sauvegarde:
	std::ofstream settings("Config/Settings.txt", std::ios::trunc); //ouverture du fichier vidé
	std::string str=language_.getString();
	settings << str << std::endl;
	settings << graphicSet_ << std::endl;
	settings << volume_ << std::endl;
	settings.close();
}

void SettingsScreen::use(RenderWindow& window)
{
	/*
	méthode principale contenant la boucle globale (tant que le menu est ouvert)
	*/
	//chargement des paramètres
	load();
	//mise en marche de la musique:
	if (!music_.openFromFile("Assets/GraphicSet/" + graphicSet_ + "/Musics/" + "SettingsScreen.mp3")) {
		std::cout<< "erreur musique" << std::endl;
	}
	music_.play();
	//ouverture du menu avec animation:
	opened_ = true;
	openingAnimation(window);
	//boucle globale:
	while (opened_ && window.isOpen()) {
		Menu::use(window);
		load(); //rechargement (en cas de changement de graphicSet, de volume ou de langue)
		draw(window); //dessin
		window.display();//affichage
	}
	//fermeture:
	closingAnimation(window);
	music_.stop();
}

void SettingsScreen::doSomething(RenderWindow& window)
{
	/*
	Chaque bouton active un effet sonore (selection) 
	*/
	//changement de langue:
	if (previousLanguage_.isIn(mousePosView_)) {
		soundEffect_.playSelection();
		previousLanguage();
	}
	else if (nextLanguage_.isIn(mousePosView_)) {
		soundEffect_.playSelection();
		nextLanguage();
	}
	//changement de gaphicSet:
	else if (previousGraphicSet_.isIn(mousePosView_)) {
		soundEffect_.playSelection();
		previousGraphicSet();
		soundEffect_.reload();
		//actualisation de musique:
		music_.stop();
		if (!music_.openFromFile("Assets/GraphicSet/" + graphicSet_ + "/Musics/" + "SettingsScreen.mp3")) {
			std::cout << "erreur musique" << std::endl;
		}
		music_.play();
	}
	else if (nextGraphicSet_.isIn(mousePosView_)) {
		soundEffect_.playSelection();
		nextGraphicSet();
		soundEffect_.reload();
		//actualisation de la musique:
		music_.stop();
		if (!music_.openFromFile("Assets/GraphicSet/" + graphicSet_ + "/Musics/" + "SettingsScreen.mp3")) {
			std::cout << "erreur musique" << std::endl;
		}
		music_.play();
	}
	//changement de volume:
	else if (downSound_.isIn(mousePosView_)) {
		soundEffect_.playSelection();
		lowerSound();
	}
	else if (upSound_.isIn(mousePosView_)) {
		soundEffect_.playSelection();
		upperSound();
	}
	//quitte le menu et retourne au titleScreen:
	else if (titleScreen_.isIn(mousePosView_)) {
		soundEffect_.playSelection();
		opened_ = false; //fermeture du menu
	}
	//sauvegarde les paramètres:
	save();
}

void SettingsScreen::lowerSound()
{
	/*
	méthode pour baisser le volume
	*/
	//vérifier si on est au dessus du minimum:
	if (volume_ > 4) {
		//calcul de volume_:
		volume_ -= 5;
		//application:
		globalVolume_.setGlobalVolume(volume_);
	}
	//affichage:
	std::stringstream ss;
	ss << soundBase_ << volume_ << "%";
	sound_.setString(ss.str());
}

void SettingsScreen::upperSound()
{
	/*
	méthode pour monter le volume
	*/
	//vérifier si on est au dessous du maximum:
    if (volume_ < 100)
    {
		//calcul de valume_:
        volume_+=5;
		//application:
		globalVolume_.setGlobalVolume(volume_);
    }
	//affichage:
    std::stringstream ss;
    ss << soundBase_ << volume_ << "%";
    sound_.setString(ss.str());
}

void SettingsScreen::previousGraphicSet()
{
	/*
	méthode appliquer le graphicSet précédent
	*/
	std::vector<std::string> names = getGraphicSetNames();
	//calcul de graphicSetNumber_:
	if (graphicSetNumber_ > 0)
	{
		graphicSetNumber_ = (graphicSetNumber_ - 1);
		std::string str;
	}
	else {
		graphicSetNumber_ = names.size() - 1;
	}
	//changement de graphicSet_:
	graphicSet_ = names[graphicSetNumber_];
	//adaptation:
	texture_.loadFromFile("Assets/GraphicSet/" + graphicSet_ + "/icon.png");
	icon_->setTexture(&texture_);
	
}

void SettingsScreen::nextGraphicSet()
{
	/*
	méthode pour appliquer le graphicSet suivant
	*/
	std::vector<std::string> names = getGraphicSetNames();
	//calcul de graphicSetNumber_:
	graphicSetNumber_ = (graphicSetNumber_ + 1) % names.size();
	//changement de graphicSet_:
	graphicSet_ = names[graphicSetNumber_];
	//application:
	texture_.loadFromFile("Assets/GraphicSet/" + graphicSet_ + "/icon.png");
	icon_->setTexture(&texture_);
}

void SettingsScreen::previousLanguage()
{
	/*
	méthode pour appliquer le langage précédent
	*/
	//calcul de languageNumber_:
	std::vector<std::string> names = getLanguageNames();
	if (names.empty()) {
		return;
	}
	languageNumber_ = (languageNumber_ - 1);
	if (languageNumber_ < 0) {
		languageNumber_ = (int)names.size() - 1;
	}
	//changement de langue
	language_.setString(names[languageNumber_]);
}
void SettingsScreen::nextLanguage()
{
	/*
	méthodep our appliquer le langage suivant
	*/
	//calcul de languageNumber_:
	std::vector<std::string> names = getLanguageNames();
	if (names.empty()) {
		return;
	}
	languageNumber_ = (languageNumber_ + 1) % names.size();
	//changement de langue:
	language_.setString(names[languageNumber_]);
}


void SettingsScreen::draw(RenderWindow& window)
{
	/*
	méthode pour dessiner le menu de paramètres
	*/
	//dessine tout ce qui n'est pas déja dessiné dans Menu:
	window.draw(language_);
	window.draw(sound_);
	window.draw(*icon_);
}

void SettingsScreen::setLanguage()
{
	/*
	méthode pour appliquer la langue au menu de paramètres
	*/
	//adapte les textes à la langue choisie:
	std::ifstream lang("Config/Settings.txt");
	std::string str;
	lang >> str;
	lang.close();
	std::ifstream texts("Config/Languages/"+str + "/SettingsScreen.txt");
	str.clear();
	getline(texts, str);
	setTitle(str);
	str.clear();
	getline(texts, str);
	soundBase_ = str;
	str.clear();
	texts >> str;
	titleScreen_.setText(str);
	texts.close();
}

std::vector<std::string> SettingsScreen::getGraphicSetNames()
{
	/*
	méthode pour trouver tout les noms des graphicSet
	*/
	std::vector<std::string> names;
	namespace fs = std::filesystem;
	std::string graphicSetsDir = "Assets/GraphicSet/";
	if (!fs::exists(graphicSetsDir)) {
		graphicSetsDir = "./GraphicSet/";
	}
	for (const auto& entry : fs::directory_iterator(graphicSetsDir)) {
		if (entry.is_directory()) {
			std::string folderName = entry.path().filename().string();
			if (isGraphicSetValid(graphicSetsDir + folderName)) {
				names.push_back(folderName);
			}
		}
	}
	return names;
}

void SettingsScreen::render(RenderWindow& window)
{
	/*
	méthode d'affichage du menu de paramètres
	*/
	window.clear(); //vide la fenetre
	window.draw(*background_); //dessine le fond
	Menu::render(window);
}

bool SettingsScreen::isGraphicSetValid(const std::string path)
{
	// Si le graphic set ne contient pas les dossiers Backgrounds,Musics et Sounds, il n'est pas valide
	if (!std::filesystem::exists(path + "/Backgrounds")) {
		return false;
	}
	if (!std::filesystem::exists(path + "/Musics")) {
		return false;
	}
	if (!std::filesystem::exists(path + "/Sounds")) {
		return false;
	}
	return true;
}

int SettingsScreen::calculateLanguageNumber(const std::string path)
{
	std::vector<std::string> names = getLanguageNames();
	for (size_t i = 0; i < names.size(); i++) {
		if (names[i] == path) {
			return (int)i;
		}
	}
	// If not found, return 0 as a safe default (first language)
	return 0;
}

std::vector<std::string> SettingsScreen::getLanguageNames()
{
	std::vector<std::string> names;
	namespace fs = std::filesystem;
	std::string translationDir = "Config/Languages/";
	if (!fs::exists(translationDir)) {
		translationDir = "./Languages/";
	}
	for (const auto& entry : fs::directory_iterator(translationDir)) {
		std::cout << "Checking entry: " << entry.path() << std::endl;
		if (entry.is_directory()) {
			std::string folderName = entry.path().filename().string();
			names.push_back(folderName);
			std::cout << "Found language: " << folderName << std::endl;
		}
	}
	std::cout << "Total languages found: " << names.size() << std::endl;
	return names;
}


