#include "GameOverScreen.h"

/*
Class pour afficher l'écran de fin de jeu.
Auteur: Estevan Schmitt
*/
GameOverScreen::GameOverScreen(Vector2f windowSize) : Menu(windowSize,"Game Over!"),
titleScreen_(windowSize.x * 0.5f, windowSize.y * 0.87f, "Quit", windowSize.x * 0.25f, windowSize.y * 0.12f)
{
	/*
	constructeur de GameOverScreen
	*/
	//mise en place du Text du nom:
	playerName_.setFont(font_);
	playerName_.setCharacterSize(33);
	playerName_.setOutlineColor(Color(0, 0, 0, 255));
	playerName_.setOutlineThickness(3);	
	FloatRect nameBounds = playerName_.getLocalBounds();
	playerName_.setOrigin(Vector2f(nameBounds.left + nameBounds.width / 2.0f, nameBounds.top + nameBounds.height / 2.0f));
	playerName_.setPosition(Vector2f(windowSize.x * 0.4f, windowSize.y * 0.55f));
	//initialisation du texte du nom du joueur:
	newScore_.playerName = "";
	//mise en place des boutons:
	Buttons_.push_back(&titleScreen_);
	//mise en place des textes:
	std::string path;
	std::ifstream langage("Config/Settings.txt");
	getline(langage, path);
	langage.close();
	std::ifstream ifs("Config/Languages/" + path + "/GameOverScreen.txt");
	std::string str;
	getline(ifs, str);
	title_.setString(str);
	getline(ifs, str);
	score_.setString(str);
	getline(ifs, str);
	playerName_.setString(str);
	getline(ifs, str);
	titleScreen_.setText(str);
	ifs.close();
	
}

void GameOverScreen::CheckCommand(RenderWindow& window)
{
	/*
	gestion des évènements
	*/
	//initialisation des variables:
	Event event;
	std::string name;
	mousePosWindow_ = Mouse::getPosition(window);
	mousePosView_ = window.mapPixelToCoords(mousePosWindow_);
	//selection/déselections du bouton:
	if (titleScreen_.isIn(mousePosView_)) {
		titleScreen_.select();
	}
	else {
		titleScreen_.unselect();
	}
	//boucle d'évènements:
	while (window.pollEvent(event)) {
		name = playerName_.getString(); //nom du joueur
		switch (event.type) {
		case Event::Closed://fermeture
			window.close();
			break;
		case Event::KeyPressed://fermeture de l'écran de fin de partie
			if (event.key.code == Keyboard::Escape) {
				opened_ = false;
			};
		case Event::MouseButtonPressed://click sur bouton
		{
			if (event.mouseButton.button == sf::Mouse::Left) {
				doSomething(window);
			}
		};
		break;
		case Event::TextEntered://prise en compte des entrées clavier pour le nom
			if (event.text.unicode < 128 && event.text.unicode>31 || event.text.unicode==9){
				name.push_back(static_cast<char>(event.text.unicode));
				newScore_.playerName.push_back(static_cast<char>(event.text.unicode));
			}
			else
			{
				if (event.text.unicode==8 && newScore_.playerName.size() > 0)
				{
					name.pop_back();
					newScore_.playerName.pop_back();
				}
			}
			playerName_.setString(name);
			break;
		default:
			break;
		}
	}
}

void GameOverScreen::use(RenderWindow& window)
{
	/*
	méthode principale avec la boucle globale(tant que l'écran de fin de partie est ouvert)
	*/
	//mise en place du menu de fin de partie
	setBackground(); //ici on utilise setBackground et non setGraphicSet car on a besoin de mettre le fond et la musique qu'une seule fois.
	openingAnimation(window);
	//boucle globale:
	while (opened_ && window.isOpen()) {
		Menu::use(window);
		render(window);
		window.display();
	}
	//fermeture:
	closingAnimation(window);
	music_.stop();
}

void GameOverScreen::doSomething(RenderWindow& windo)
{
	/*
	méthode pour gérer les intéractions(clics) de l'utilisateur
	*/
	//retour à lécran titre:
	if (titleScreen_.isIn(mousePosView_)) {
		save();
		soundEffect_.playSelection();
		opened_ = false;
	}
}

void GameOverScreen::save()
{
	/*
	méthode pour sauvegarder les 10 meilleurs score (en prenant en compte le score de la derniere partie)
	*/
	//initialisation des variables:
	std::vector<FinalScore> scoreboard;
	FinalScore score;
	int nbOfScores;
	//chargements des scores enregistrés:
	std::ifstream ifs("Config/scoreboard.txt");
	ifs >> nbOfScores;
	ifs.ignore();
	for(int i=0;i<nbOfScores;i++){
		getline(ifs, score.playerName);
		ifs >> score.score;
		ifs.ignore();
		scoreboard.push_back(score);
		
	}
	ifs.close();
	//tri:
	scoreboard.push_back(newScore_);
	sortScoreboard(scoreboard);
	if (scoreboard.size() == 11) {
		scoreboard.pop_back();
	}
	//sauvegarde:
	std::ofstream ofs("Config/scoreboard.txt", std::ios::trunc);
	ofs << scoreboard.size()<<std::endl;
	for (int i = 0; i < scoreboard.size(); i++)
	{
		ofs << scoreboard[i].playerName << std::endl;
		ofs << scoreboard[i].score << std::endl;
	}
	ofs.close();
}

void GameOverScreen::render(RenderWindow& window)
{
	/*
	méthode pour affhicher l'écran de fin de partie
	*/
	window.clear();//vide la fenetre
	//affichage:
	Menu::render(window);
	window.draw(playerName_);
	window.draw(score_);
}

void GameOverScreen::setBackground()
{
	/*
	méthode pour appliquer le graphicSet (ici seulement le fond) et pour mettre le volume/la musique
	*/
	//initialisation de volume(vol) et recherche du chemin vers le graphicSet
	float vol;
	std::string path;
	std::ifstream graphics("Config/Settings.txt");
	getline(graphics, path);
	path.clear();
	getline(graphics, path);
	graphics >> vol;
	graphics.close();
	//application:
	texture_.loadFromFile("Assets/GraphicSet/" + path + "/Backgrounds/" + "GameOverScreen.jpg");
	texture_.setSmooth(true);
	background_->setTexture(&texture_);
	globalVolume_.setGlobalVolume(vol);
	if (!music_.openFromFile("Assets/GraphicSet/" + path + "/Musics/" + "GameOverScreen.mp3")) {
		std::cout << "erreur musique" << std::endl;
	}
	music_.play();
}

void GameOverScreen::sortScoreboard(std::vector<FinalScore>& scoreboard)
{
	/*
	méthode pour trier le tableau des score
	scoreboard est un tableau de FinalScore (structure définie dans ScoreboardScreen.h) stockant les scores
	*/
	//tri:
	for (int i = 0; i < scoreboard.size(); i++)
	{
		int max = i;
		for (int j= i; j < scoreboard.size(); j++)
		{
			if (scoreboard[max].score < scoreboard[j].score) {
				max = j;
			}
		}
		FinalScore temp = scoreboard[i];
		scoreboard[i] = scoreboard[max];
		scoreboard[max] = temp;
	}
}

void GameOverScreen::update(RenderWindow& window, unsigned int finalScore)
{
	//réinitialisation des variables:
	opened_ = true;
	newScore_.playerName = "";
	newScore_.score = finalScore;
	Vector2f windowSize = (Vector2f) window.getView().getSize();
	//remise en place des textes:
	std::string path;
	std::ifstream langage("Config/Settings.txt");
	getline(langage, path);
	langage.close();
	std::ifstream ifs("Config/Languages/" + path + "/GameOverScreen.txt");
	std::string str;
	getline(ifs, str);
	title_.setString(str);
	getline(ifs, str);
	score_.setString(str);
	getline(ifs, str);
	playerName_.setString(str);
	//mise en place du Text du score
	std::stringstream ss;
	std::string str2 = score_.getString();
	ss << str2 << newScore_.score << " points" << std::endl;
	score_.setFont(font_);
	score_.setCharacterSize(32);
	score_.setString(ss.str());
	score_.setOutlineColor(Color(0, 0, 0, 255));
	score_.setOutlineThickness(3);
	FloatRect scoreBounds = score_.getLocalBounds();
	score_.setOrigin(Vector2f(scoreBounds.left + scoreBounds.width / 2.0f, scoreBounds.top + scoreBounds.height / 2.0f));
	score_.setPosition(Vector2f(windowSize.x * 0.5f, windowSize.y * 0.5f));
}
