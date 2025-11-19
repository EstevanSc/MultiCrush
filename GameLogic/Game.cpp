#include "Game.h"
#include <iostream>
#include <filesystem>
/*
Class pour la gestion du jeu.
Auteurs: Estevan Schmitt/Louis Invernizzi
*/
Game::Game(Vector2f windowSize) :titlescreen_(windowSize.x * 0.88f, windowSize.y * 0.1f, "TitleScreen", windowSize.x * 0.17f, windowSize.y * 0.08f), grid_(windowSize),
background_(Vector2f(960, 540)), gridBackground_(Vector2f(400, 400)), gameOver_(windowSize)
{
	/*
	constructeur de Game
	*/
	//initialisation des variables:
	shampoing_ = 0;//champ contenant les points (score)
	coup_ = 10;//compteur de coups restants
	playing_ = true;//booléen : partie en cours
	nbSelected_ = 0;//nombre de bonbons sélectionnés
	//positions des bonbons sélectionnés
	posx1_ = 0;
	posx2_ = 0;
	posy1_ = 0;
	posy2_ = 0;
	//mise en place de l'image de la grille:
	gridBackground_.setPosition(grid_.getCandyPos(0,0)-Vector2f(20,20));
	//mise en place des textes:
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
	title_.setFont(font_);
	title_.setCharacterSize(46);
	title_.setString("Multi Crush");
	title_.setOutlineColor(Color(0, 0, 0, 255));
	title_.setOutlineThickness(3);
	FloatRect titleBounds = title_.getLocalBounds();
	// calcul explicite du centre (évite les problèmes de nommage des membres)
	float centerX = titleBounds.left + titleBounds.width * 0.5f;
	float centerY = titleBounds.top  + titleBounds.height * 0.5f;
	title_.setOrigin(centerX, centerY);
	title_.setPosition(Vector2f(windowSize.x * 0.5f, windowSize.y * 0.15f));
	score_.setFont(font_);
	score_.setCharacterSize(23);
	score_.setOutlineColor(Color(0, 0, 0, 255));
	score_.setOutlineThickness(3);
	score_.setString("score : 0");
	FloatRect scoreBounds = score_.getLocalBounds();
	score_.setOrigin(Vector2f(scoreBounds.left + scoreBounds.width / 2.0f, scoreBounds.top + scoreBounds.height / 2.0f));
	score_.setPosition(Vector2f(windowSize.x * 0.055f, windowSize.y * 0.65f));
	mouvements_.setFont(font_);
	mouvements_.setCharacterSize(23);
	mouvements_.setOutlineColor(Color(0, 0, 0, 255));
	mouvements_.setOutlineThickness(3);
	mouvements_.setString("mouvements : 10");
	FloatRect mouvementsBounds = mouvements_.getLocalBounds();
	mouvements_.setOrigin(Vector2f(mouvementsBounds.left + mouvementsBounds.width / 2.0f, mouvementsBounds.top + mouvementsBounds.height / 2.0f));
	mouvements_.setPosition(Vector2f(windowSize.x * 0.0899f, windowSize.y * 0.75f));
	//bouclage de la musique:
	music_.setLoop(true);
	//adaptation des texts au language:
	setLanguage();
	//actualisation de la grille(sans donner de points car démarage de la partie) pour enlever les combinaisons
	int points = 1;
	int cpt = 0;
	while (points != 0)
	{
		bool combo = (cpt != 0);
		points = grid_.refresh(combo, posx1_, posy1_, posx2_, posy2_);
		cpt++;
		grid_.resetPower();//on retire les super bonbons
	}
}

void Game::play(RenderWindow& window)
{
	/*
	méthode principale avec boucle globale (tant que la partie est en cours)
	*/
	//initialisation des variables:
	playing_ = true;
	int points = 1;
	int cpt = 0;
	//mise en place des graphismes et de la langue
	setGraphics();
	grid_.reloadTextures();
	setLanguage();
	openingAnimation(window);
	//boucle globale:
	while (playing_ && window.isOpen()) {
		while (coup_>0 && playing_ && window.isOpen())//en jeu
		{
			render(window);
			CheckCommand(window);
			refreshGame(window);
		}
		if (coup_ == 0) {//partie finie
			music_.stop();
			//retirer la sauvegarde:
			std::ofstream ofs("Config/GameSave.txt", std::ios::trunc);
			ofs.close();
			//ouverture de l'écran de fin de partie:
			closingAnimation(window);
			grid_.reset();
			gameOver_.update(window, shampoing_);
			gameOver_.use(window);
		}
		else//fermeture et sauvegarde de la partie (si la fenetre est fermée ou le bouton(retour à l'écran titre) est cliqué
		{
			music_.stop();
			closingAnimation(window);
			save();
		}
		playing_ = false;
	}
}

void Game::reset(RenderWindow& window)
{
	/*
	redémarage d'une partie
	*/
	//réinitialisation des variables:
	shampoing_ = 0;
	coup_ = 10;
	posx1_ = 0;
	posx2_ = 0;
	posy1_ = 0;
	posy2_ = 0;
	nbSelected_ = 0;
	setLanguage();
	int points = 1;
	int cpt = 0;
	//actualisation de la grille(pour enlever les combinaisons présentes):
	grid_.reset();
	while (points != 0)
	{
		bool combo = (cpt != 0);
		points = grid_.refresh(combo, posx1_, posy1_, posx2_, posy2_);
		cpt++;
		grid_.resetPower();
	}
}

void Game::render(RenderWindow& window)
{
	/*
	affichage
	*/
	//vidage de fenetre:
	window.clear();
	//dessin:
	window.draw(background_);
	window.draw(gridBackground_);
	grid_.draw(window);
	titlescreen_.draw(window);
	window.draw(title_);
	std::stringstream ss;
	ss << scoretext_ << shampoing_;
	score_.setString(ss.str());
	window.draw(score_);
	std::ostringstream ss2;
	ss2 << movetext_ << coup_;
	mouvements_.setString(ss2.str());
	window.draw(mouvements_);
	//affichage:
	window.display();
}

void Game::CheckCommand(RenderWindow& window)
{
	/*
	gestion des évènements
	*/
	Event event;
	//boucle d'évènements
	while (window.pollEvent(event)) {
		//initialisation des variables:
		mousePosWindow_ = Mouse::getPosition(window);
		mousePosView_ = window.mapPixelToCoords(mousePosWindow_);
		//sélection/désélection du bouton:
		if (titlescreen_.isIn(mousePosView_)) {
			titlescreen_.select();
		}
		else
		{
			titlescreen_.unselect();
		}
		//évènement
		switch (event.type) {
		case Event::Closed://fermeture de la fenetre
			save();
			music_.stop();
			window.close();
			break;
		case Event::KeyPressed://fermeture de la partie (lorsque l'on appuie sur Echap)
			if (event.key.code == Keyboard::Escape) {
				save();
				music_.stop();
				playing_ = false;
			};
			break;
		case Event::MouseButtonPressed://gestion du clic gauche
			if (event.mouseButton.button == sf::Mouse::Left) {
				doSomething(window);
			}
			break;
		default:
			break;
		}
	}
}

void Game::doSomething(RenderWindow& window)
{
	/*
	gestion des clics gauches
	*/
	//gestion de sélection d'un bonbon
	if (grid_.checkIfClicked(mousePosView_)) {
		//effet sonore:
		soundEffect_.playSelection();
		switch (nbSelected_)
		{
		case 0://selection du premier bonbon
			posx1_ = clickedCandy().x;
			posy1_ = clickedCandy().y;
			grid_.select(posx1_, posy1_);
			nbSelected_++;
			break;
		case 1://selection du deuxieme bonbon et mouvement(si possible)
			//selection:
			posx2_ = clickedCandy().x;
			posy2_ = clickedCandy().y;
			grid_.select(posx2_, posy2_);
			//interaction entre super bonbons si possible:
			if (interactionPossible()) {
				soundEffect_.playMovement();
				coup_--;
				Vector2f pos1 = grid_.getCandyPos(posx1_, posy1_);
				Vector2f pos2 = grid_.getCandyPos(posx2_, posy2_);
				animation(posx1_, posy1_, pos2, window);
				animation(posx2_, posy2_, pos1, window);
				grid_.swapCandies(posx1_, posy1_, posx2_, posy2_);
				shampoing_ +=grid_.interaction(posx1_, posy1_, posx2_, posy2_);
				refreshGame(window);
			}
			//coup possible(forme une combinaison):
			else if (coupPossible()) {
				soundEffect_.playMovement();
				coup_--;
				Vector2f pos1 = grid_.getCandyPos(posx1_, posy1_);
				Vector2f pos2 = grid_.getCandyPos(posx2_, posy2_);
				animation(posx1_, posy1_, pos2, window);
				animation(posx2_, posy2_, pos1, window);
				grid_.swapCandies(posx1_, posy1_, posx2_, posy2_);
			}
			//désélection des bonbons
			grid_.unselect(posx1_, posy1_);
			grid_.unselect(posx2_, posy2_);
			nbSelected_ = 0;
			//actualisation de la grille (suppression des combinaisons et ajout de points):
			refreshGame(window);
			refreshanimation(window);
			//gestion du cas où aucun coup est possible:
			if (grid_.isDeadEnd()) {
				grid_.randomize();
				refreshGame(window);
			}
			break;
		default:
			break;
		}
	}
	//retour à l'écran titre grâce au bouton:
	if (titlescreen_.isIn(mousePosView_)) {
		soundEffect_.playSelection();
		playing_ = false;
	}
}

Vector2i Game::clickedCandy()
{
	/*
	méthode renvoyant les indices du bonbons cliqué
	*/
	Vector2i position= grid_.getCandyPos(mousePosView_);
	return position;
}

bool Game::coupPossible()
{
	/*
	méthode renvoyant un booléen représentant la possibilité du coup
	*/
	return((((abs(posx1_ - posx2_) == 1) && (posy1_ - posy2_ == 0)) 
		|| ((abs(posy1_ - posy2_) == 1) && (posx1_ - posx2_ == 0))) //avec ce ou nous savons si les bonbons sont suffisament proches
		&& grid_.checkCombinaison(posx1_, posy1_, posx2_, posy2_)); //avec ce et nous savons si le coup crée une combinaison
}

bool Game::interactionPossible()
{
	/*
	méthode renvoyant un booléen représentant la possibilité de faire une intéraction entre 2 super bonbons
	*/
	if (((abs(posx1_ - posx2_) == 1) && (posy1_ - posy2_ == 0))
		|| ((abs(posy1_ - posy2_) == 1) && (posx1_ - posx2_ == 0))) //avec ce ou nous savons si les bonbons sont suffisament proches
	{
		int pow1 = grid_.getCandyPower(posx1_, posy1_);
		int pow2 = grid_.getCandyPower(posx2_, posy2_);
		if (pow1 != 0 && pow2 != 0) {//si les deux bonbons ont un pouvoir
			return true;
		}
		else if ((pow1 == 4 || pow2 == 4)) {//s'il y a au moins une disco
			return true;
		}
	}
	return false;
}

void Game::setLanguage()
{
	/*
	cette méthode adapte les textes à la langue choisie
	*/
	//recherche de langue choisie:
	std::string language_;
	std::ifstream language("Config/Settings.txt");
	getline(language, language_);
	language.close();
	//application de langue:
	std::ifstream ifs("Config/Languages/" + language_ + "/Game.txt");
	std::string text;
	getline(ifs, scoretext_);
	getline(ifs, movetext_);
	getline(ifs, text);
	titlescreen_.setText(text);
	ifs.close();
}

void Game::setGraphics()
{
	/*
	application du graphicSet, charges les textures et le son
	*/
	float vol;//volume
	//actualisation des effets sonores:
	soundEffect_.reload();
	//msie en place des paramètres:
	std::ifstream graphics("Config/Settings.txt");
	getline(graphics, graphicSet_);
	graphicSet_.clear();
	getline(graphics, graphicSet_);
	graphics >> vol;
	graphics.close();
	//application des textures:
	texture_.loadFromFile("Assets/GraphicSet/" + graphicSet_ + "/Backgrounds/" + "GameScreen.jpg"); //fond
	texture_.setSmooth(true);
	background_.setTexture(&texture_);
	gridTexture_.loadFromFile("Assets/GraphicSet/" + graphicSet_ + "/full_inventory.png"); //grille
	gridTexture_.setSmooth(true);
	gridBackground_.setTexture(&gridTexture_);
	//mise en route de la musique:
	globalVolume_.setGlobalVolume(vol);
	if (!music_.openFromFile("Assets/GraphicSet/" + graphicSet_ + "/Musics/" + "Game.mp3")) {
		std::cout << "erreur musique" << std::endl;
	}
	music_.play();
}

void Game::save() const
{
	/*
	méthode pour sauvegarder la partie en cours
	*/
	std::ofstream ofs("Config/GameSave.txt", std::ios::trunc);
	ofs << shampoing_ << std::endl; //sauvegarde du score
	ofs << coup_ << std::endl; //sauvegarde des mouvements restants 
	grid_.save(ofs); //sauvegarde de la grille
	ofs.close();
}

void Game::load()
{
	/*
	chargement de la partie en cours
	*/
	std::ifstream ifs("Config/GameSave.txt");
	ifs >> shampoing_; //points (score)
	ifs >> coup_;//mouvements
	grid_.load(ifs);//grille
	ifs.close();
}

void Game::animation(int posx, int posy, Vector2f newpos,RenderWindow& window)
{
	/*
	animation de déplacement d'un bonbon en posx,posy a la position newpos
	*/
	//initialisation des variables:
	Clock clock;
	Vector2f delta = newpos - grid_.getCandyPos(posx, posy); // différence entre les position en x et en y
	float distance = (grid_.getCandyPos(posx, posy) - newpos).x;
	if (distance == 0) {
		distance = (grid_.getCandyPos(posx, posy) - newpos).y;
	}
	float distinit = distance; //distance initiale
	//animation:
	while (distinit*distance>0)
	{
		//calcul de la nouvelle distance:
		distance = (grid_.getCandyPos(posx, posy) - newpos).x; 
		if (distance == 0) {
			distance = (grid_.getCandyPos(posx, posy) - newpos).y;
		}
		//mouvement à interval de temps réguliers:
		if (clock.getElapsedTime().asMicroseconds() > 100) {
			clock.restart();//redémarage de l'horloge
			//mouvement:
			Vector2f temp = delta / 15.f;
			Vector2f temppos = grid_.getCandyPos(posx, posy) + temp;
			if(distinit * distance > 0)
			{
				grid_.moveCandy(posx, posy, temppos);
				render(window);
			}
		}
	}
	//mise en place du bonbon à la position exacte:
	grid_.moveCandy(posx, posy, newpos);
}

void Game::refreshanimation(RenderWindow& window)
{
	/*
	animation à la suppression des combinaisons pour faire redescendre les bonbons
	*/
	//initialisation des variables:
	int cptError = 1; //compteur de bonbons pas encore arrivés à destination finale
	Clock clock;
	float distancex; //distance à parcourir sur l'axe x
	float distancey; //distance à parcourir sur l'axe y
	do
	{
		//mouvement à interval de temps régulier:
		if(clock.getElapsedTime().asMicroseconds() > 100)
		{
			cptError = 0;
			clock.restart();//redémarage de l'horloge
			//calcul des nouvelles positions:
			float posx = 120.f + window.getView().getSize().x * 0.2f;
			float posy = 40.f + window.getView().getSize().y * 0.2f;
			for (int i = 0; i < 10; i++)
			{
				for (int j = 0; j < 10; j++){
					//déplacement:
					Vector2f newpos = Vector2f(posx, posy);
					Vector2f pos = grid_.getCandyPos(i, j);
					Vector2f temppos;
					distancex = pos.x -posx;
					distancey = pos.y -posy;
					temppos.x = (pos.x - distancex / 10.f);
					temppos.y = (pos.y - distancey / 10.f);
					if (distancex > 0.5 || distancex < -0.5 || distancey > 0.5 || distancey < -0.5) {
						grid_.moveCandy(i, j, temppos);
						
					}
					else {
						grid_.moveCandy(i, j, newpos); //remise en place du bonbon si la position finale est dépassée
					}
					if (distancex > 0.5 || distancex < -0.5 || distancey > 0.5 || distancey < -0.5) {
						cptError++; //le bonbon n'est pas encore à la destination finale
					}
					//calcul des position suivante
					posy += 40.f;
				}
				posx = posx + 40.f;
				posy = 40.f + window.getView().getSize().y * 0.2f;
			}
			render(window); //affichage
		}
	} while (cptError > 0);
}

void Game::refreshGame(RenderWindow& window)
{
	/*
	méthode pour suppression des combinaisons avec animation 
	*/
	//initialisation des variables:
	int points = 1;
	int cpt = 0; //compteur du nombre de tour de boucle
	grid_.resterMultiplicator();
	while (points != 0)
	{
		cpt++;
		//suppression des combinaisons:
		bool combo = (cpt != 0);
		points = grid_.refresh(combo, posx1_, posy1_, posx2_, posy2_);
		shampoing_ += points;//affectation des points
		//effet sonore:
		if (points != 0) {
			soundEffect_.playDestruction();
		}
		//animations
		refreshanimation(window);
	}
}

void Game::closingAnimation(RenderWindow& window)
{
	/*
	animation de transition lors du la fermeture de la partie, un rectangle change d'opacité jusqu'a devenir opaque
	*/
	//initialisation des variables:
	RectangleShape transition(window.getView().getSize());
	Clock clock;
	transition.setFillColor(Color(0, 0, 0, 0));
	int x = 0;
	//animation:
	while (x < 255)
	{
		CheckCommand(window); //desélectionne les boutons si besoin
		//changement d'opacité si possible à intervalle de temps régulier:
		if (clock.getElapsedTime().asMicroseconds() > 100 && x < 255) {
			clock.restart();
			x += 7;
			if (x>255)
			{
				x = 255;
			}
			transition.setFillColor(Color(0, 0, 0, x));
			//affichage:
			window.clear();
			window.draw(background_);
			window.draw(gridBackground_);
			grid_.draw(window);
			titlescreen_.draw(window);
			window.draw(title_);
			std::stringstream ss;
			ss << scoretext_ << shampoing_;
			score_.setString(ss.str());
			window.draw(score_);
			std::ostringstream ss2;
			ss2 << movetext_ << coup_;
			mouvements_.setString(ss2.str());
			window.draw(mouvements_);
			window.draw(transition);
			window.display();
		}
	}
}

void Game::openingAnimation(RenderWindow& window)
{
	/*
	animation de transition lors du l'ouverture de la partie, un rectangle change d'opacité jusqu'a devenir opaque
	*/
	//initialisation des variables:
	RectangleShape transition(window.getView().getSize());
	Clock clock;
	transition.setFillColor(Color(0, 0, 0, 255));
	int x = 255;
	//animation:
	while (x > 0)
	{
		CheckCommand(window); //desélectionne les boutons si besoin
		//changement d'opacité si possible à intervalle de temps régulier:
		if (clock.getElapsedTime().asMicroseconds() > 100 && x>0) {
			clock.restart();
			x -= 7;
			if (x<0)
			{
				x = 0;
			}
			transition.setFillColor(Color(0, 0, 0, x));
			//affichage:
			window.clear();
			window.draw(background_);
			window.draw(gridBackground_);
			titlescreen_.draw(window);
			window.draw(title_);
			std::stringstream ss;
			ss << scoretext_ << shampoing_;
			score_.setString(ss.str());
			window.draw(score_);
			std::ostringstream ss2;
			ss2 << movetext_ << coup_;
			mouvements_.setString(ss2.str());
			window.draw(mouvements_);
			window.draw(transition);
			window.display();
		}
	}
}