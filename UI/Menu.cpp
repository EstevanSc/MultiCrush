#include "Menu.h"
#include <filesystem>

using namespace sf;
/*
Class pour la gestion de tout les menus
Auteur: Estevan Schmitt
*/
Menu::Menu(Vector2f windowSize, std::string title)
{
	/*
	constructeur de Menu
	*/
	//initialisation des variables:
	windowSize_ = windowSize;
	background_ = new RectangleShape(Vector2f(980, 540));
	// set up de la police static font_ si elle n'est pas encore chargée
	if (!font_.getInfo().family.size()) {
		namespace fs = std::filesystem;
		std::string fontsDir = "Assets/Fonts/";
		if(!fs::exists(fontsDir) ) {
			fontsDir = "./Fonts/";
		}
			std::string fontPath;
			for (const auto& entry : fs::directory_iterator(fontsDir)) {
				if (!entry.is_regular_file()) continue;
				std::string ext = entry.path().extension().string();
				std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c){ return std::tolower(c); });
				if (ext == ".ttf") {
					fontPath = entry.path().string();
					std::cout << "Font loaded from: " << fontPath << std::endl;
					break;
				}
				else {
					std::cerr << ext << " is not a valid font file." << std::endl;
				}
			}
		if (!fontPath.empty()){
			if (!font_.loadFromFile(fontPath)) {
				std::cerr << "Game: Failed to load font from " << fontPath << std::endl;
			}
		}
		else {
			std::cerr << "Game: No valid font file found in " << fontsDir << std::endl;
		}
	}

	opened_ = true;
	//mise en place du titre:
	title_.setFont(font_);
	title_.setCharacterSize(46);
	title_.setString(title);
	FloatRect titleBounds = title_.getLocalBounds();
	title_.setOrigin(Vector2f(titleBounds.left + titleBounds.width / 2.0f, titleBounds.top + titleBounds.height / 2.0f));
	title_.setPosition(Vector2f(windowSize_.x * 0.5f, windowSize_.y * 0.15f));
	title_.setOutlineColor(sf::Color(0, 0, 0, 255));
	title_.setOutlineThickness(3);
	//bouclage de la musique sur elle même:
	music_.setLoop(true);
}

void Menu::CheckCommand(RenderWindow& window) 
{
	/*
	gestion des événements
	*/
	//déclaration de l'évènement:
	Event event;
	//actualisation de la position de la souri:
	mousePosWindow_ = Mouse::getPosition(window);
	mousePosView_ = window.mapPixelToCoords(mousePosWindow_);
	//sélection ou désélection des boutons:
	for (std::vector<Button*>::iterator it = Buttons_.begin(); it != Buttons_.end(); it++) {
		if ((*it)->isIn(mousePosView_)) {
			(*it)->select();
		}
		else {
			(*it)->unselect();
		}
	}
	//gestion des évènement:
	while (window.pollEvent(event)) {
		switch (event.type) {
		case Event::Closed: //fermeture de l'application (fermeture manuelle)
			window.close();
			break;
		case Event::KeyPressed: //fermeture du menu (bouton échap)
			if (event.key.code == Keyboard::Escape) {
				opened_=false;
			};
			break;
		case Event::MouseButtonPressed:  //gestion des clics
			{
				if (event.mouseButton.button == sf::Mouse::Left) {
					doSomething(window);
				}
			};
			break;
		default:
			break;
		}
	}
}

void Menu::setGraphicSet()
{
	/*
	Méthode purement virtuelle déclarée pour pouvoir appellés celles appartenant aux menus respectifs.
	*/
}

void Menu::setLanguage()
{
	/*
	Méthode purement virtuelle déclarée pour pouvoir appellés celles appartenant aux menus respectifs.
	*/
}

void Menu::setTitle(std::string str)
{
	/*
	changement du texte du titre
	*/
	//changement du titre:
	title_.setString(str);
	//affichage:
	FloatRect titleBounds = title_.getLocalBounds();
	title_.setOrigin(Vector2f(titleBounds.left + titleBounds.width / 2.0f, titleBounds.top + titleBounds.height / 2.0f));
	title_.setPosition(Vector2f(windowSize_.x * 0.5f, windowSize_.y * 0.15f));
}

void Menu::render(RenderWindow& window) 
{
	/*
	dessin du menu
	*/
	window.draw(*background_);
	window.draw(title_);
	for (std::vector<Button*>::iterator it = Buttons_.begin(); it != Buttons_.end(); it++) {
		(*it)->draw(window);
	}
}

void Menu::unselectAll()
{
	/*
	désélection de tout les boutons
	*/
	//désélectionne tout les boutons:
	for (std::vector<Button*>::iterator it = Buttons_.begin(); it != Buttons_.end(); it++) {
		(*it)->unselect();
	}
}

void Menu::use(RenderWindow& window)
{
	/*
	méthode a mettre dans les boucle globales des menus (tantque menu ouvert) pour affichage et gestion des évènements
	*/
	setGraphicSet(); //adapte le graphicSet (souvent uniquement le fond) 
	setLanguage();//adapte les texts à la langue choisie
	CheckCommand(window);//gère les évènements
	render(window);//dessin
}

void Menu::doSomething(RenderWindow& window)
{
	/*
	Méthode purement virtuelle déclarée pour pouvoir appellés celles appartenant aux menus respectifs.
	*/
}

void Menu::closingAnimation(RenderWindow& window)
{
	/*
	Animation de fermeture du menu
	*/
	//déclaration et initialisation des variables utiles:
	RectangleShape transition(windowSize_);
	Clock clock;
	transition.setFillColor(Color(0, 0, 0, 0));
	int x=0;
	//boucle pour arriver à l'objectif (faire disparaitre le rectangle de transition: opacité 255):
	while (x<255)
	{
		CheckCommand(window); //desélectionne les boutons si besoin
		if (clock.getElapsedTime().asMicroseconds() > 100 && x < 255) {
			//changement d'opacité du rectangle de transition:
			clock.restart();
			x+=7;
			if (x>=255)
			{
				x = 255;
			}
			transition.setFillColor(Color(0, 0, 0, x));
			//affichage:
			window.clear();
			render(window);
			window.draw(transition);
			window.display();
		}
	}
}

void Menu::openingAnimation(RenderWindow& window)
{
	/*
	Animation d'ouverture du menu
	*/
	//déclaration et initialisation des variables utiles:
	RectangleShape transition(windowSize_);
	Clock clock;
	transition.setFillColor(Color(0, 0, 0, 255));
	int x = 255;
	//boucle pour arriver à l'objectif (faire disparaitre le rectangle de transition: opacité 0):
	while (x> 0)
	{
		CheckCommand(window); //desélectionne les boutons si besoin
		if (clock.getElapsedTime().asMicroseconds() > 100 && x  > 0) {
			//changement d'opacité du rectangle de transition:
			clock.restart();
			x -= 7;
			if (x < 0)
			{
				x = 0;
			}
			transition.setFillColor(Color(0, 0, 0, x));
			//affichage:
			window.clear();
			render(window);
			window.draw(transition);
			window.display();
		}
	}
}