#include "Grid.h"
#include <iostream>
#include <fstream>
/*
Class pour gérer la grille de bonbon
Auteurs: Estevan Schmitt/Louis Invernizzi
*/
Grid::Grid(Vector2f windowSize)
{
	/*
	constructeur de la grille
	*/
	//initialisation des variables:
	windowSize_ = windowSize;//taille de la fenetre
	multiplicator_ = 10;//multiplicateur
	float posx = 120.f+windowSize_.x*0.2f;//position du premier bonbon sur l'axe horizontal
	float posy = 40.f+windowSize_.y*0.2f;//position du premier bonbon sur l'axe vertical
	for (int i = 0; i < 10; i++)
	{
		std::vector<Candy*> candiesi;
		for (int j = 0; j < 10; j++)
		{
			int type = rand() % 6;
			Candy* candyi =new Candy(type,posx,posy);
			posy += 40.f;
			candiesi.push_back(candyi);
		}
		posx = posx+40.f;
		posy = 40.f + windowSize_.y * 0.2f;
		candies_.push_back(candiesi);
	}
}

Grid::~Grid()
{
	/*
	détruit la grille
	*/
	for (int i = 0; i < candies_.size(); i++)
	{
		for (int j = 0; j < candies_[i].size(); j++)
		{
			delete candies_[i][j];
		}
	}
}

void Grid::reset()
{
	/*
	méthode pour supprimer la grille et recharger les textures
	*/
	candies_[0][0]->resetTexture();
	for (int i = 0; i < candies_.size(); i++)
	{
		for (int j = 0; j < candies_[i].size(); j++)
		{
			deleteCandy(i, j);
		}
	}

}

void Grid::draw(RenderWindow& window)
{
	/*
	méthode dessinant chaque bonbon
	*/
	for (int i = 0; i < candies_.size(); i++)
	{
		for (int j = 0; j < candies_[i].size(); j++)
		{
			candies_[i][j]->draw(window);
		}
	}
}

void Grid::resetPower()
{
	/*
	méthode pour remettre les pouvoir de tout les bonbons à 0 (enlève les super bonbons pour la mise en place de la grille)
	*/
	for (int i = 0; i < 10; i++)
	{
		for (int j = 0; j < 10; j++)
		{
			setPower(0, i, j);
			if (candies_[i][j]->getType() > 6)
			{
				deleteCandy(i, j); //suppression des discos(super bonbons)
			}
		}
	}
}

void Grid::deleteCandy(int x, int y)
{
	/*
	méthode supprimant un bonbon
	*/
	//initialisation des variables:
	Vector2f pos = getCandyPos(x, 0)+Vector2f(0.f,-64.f);
	delete candies_[x][y];
	//remise en place des bonbons qui doivent tomber:
	for (int i = y; i > 0; i--)
	{
		candies_[x][i] = candies_[x][i - 1];
	}
	int type = rand() % 6;
	Candy* ncandy = new Candy(type, pos.x,pos.y); //création d'un nouveau bonbon pour tomber dans la colonne
	candies_[x][0] = ncandy;
}

bool Grid::checkIfClicked(Vector2f mousePosView)
{
	/*
	méthode vérifiant si un bonbon est cliqué (soit si il y'a un bonbon à la position mousePosView)
	*/
	for (int i = 0; i < candies_.size(); i++)
	{
		for (int j = 0; j < candies_[i].size(); j++)
		{
			if (candies_[i][j]->isIn(mousePosView)) {
				return true;
			}
		}
	}
	return false;
}

Vector2i Grid::getCandyPos(Vector2f mousePosView)
{
	/*
	méthode renvoyant les indices d'un bonbons de position mousePosView
	*/
	for (int i = 0; i < candies_.size(); i++)
	{
		for (int j = 0; j < candies_[i].size(); j++)
		{
			if (candies_[i][j]->isIn(mousePosView)) {
				return Vector2i(i,j);
			}
		}
	}
	//si la position indiqué n'est pas un bonbon:
	return Vector2i(-1, -1);
}

bool Grid::checkLine(int type, int posx, int posy)
{
	/*
	vérifie si un bonbon d'indice posx,posy est dans une combinaison horizontale de 3 ou plus
	*/
	int cpt = 0;//compteur de bonbons du meme type
	for (int i = posx - 2; i <= posx + 2; i++)
	{
		if (i != posx && i<candies_.size()) {
			if (candies_[i][posy]->getType() == type) {
				cpt++;
				if (cpt == 2) {
					return true;
				}
			}
			else {
				cpt = 0;
			}
		}
	}
	return cpt>1;
}

bool Grid::checkCol(int type, int posx, int posy)
{
	/*
	vérifie si un bonbon d'indice posx,posy est dans une combinaison verticale de 3 ou plus
	*/
	int cpt = 0; //compteur de bonbons du meme type 
	for (int i = posy - 2; i <= posy + 2; i++)
	{
		if (i != posy && i < candies_[posx].size()) {
			if (candies_[posx][i]->getType() == type) {
				cpt++;
				if (cpt == 2) {
					return true;
				}
			}
			else {
				cpt = 0;
			}
		}
	}
	return cpt>1;
}

bool Grid::checkCombinaison(int posx1, int posy1, int posx2, int posy2)
{
	/*
	on vérifie si un mouvement est possible (donc si il forme une combinaison).
	le booléen renvoyé représente la possibilité de faire le mouvement.
	*/
	//échange de bonbon:
	swapCandies(posx1, posy1, posx2, posy2);
	//vérification de combinaison:
	if (checkLine(candies_[posx2][posy2]->getType(), posx2, posy2)
		|| checkCol(candies_[posx2][posy2]->getType(), posx2, posy2)
		|| checkLine(candies_[posx1][posy1]->getType(), posx1, posy1)
		|| checkCol(candies_[posx1][posy1]->getType(), posx1, posy1)) {
		//remise en place des bonbons:
		swapCandies(posx1, posy1, posx2, posy2);
		return true;
	}
	//remise en place des bonbons:
	swapCandies(posx1, posy1, posx2, posy2);
	return false;
}

int Grid::swapCandies(int posx1, int posy1, int posx2, int posy2)
{
	/*
	méthode échangeant 2 bonbons, d'indices(posx1,posy1) et (posx2,posy2) dans le tableau de Candy*.
	cette méthode renvoie le type d'une disco si une disco est utilisée, 999 sinon.
	*/
	//échange des bonbons:
	Candy* temp = candies_[posx2][posy2];
	candies_[posx2][posy2] = candies_[posx1][posy1];
	candies_[posx1][posy1] = temp;
	//on renvoi le type d'une disco si une disco est utilisée:
	if (candies_[posx1][posy1]->getPower() == 4) {
		return candies_[posx2][posy2]->getType();
	}
	if (candies_[posx2][posy2]->getPower() == 4) {
		return candies_[posx1][posy1]->getType();
	}
	return 999;
}

int Grid::refresh(bool combo, int posx1, int posy1, int posx2, int posy2) {
	/*
	méthode supprimant les combinaisons
	*/
	int count = 0;//compteur calculant les points gagnés en enlevant les combinaisons
	//deuxième (et dernière) utilisation des sachets(super bonbons) en cours d'utilisation:
	for (int x = 0; x < candies_.size(); x++) {
		for (int y = 0; y < candies_[x].size(); y++) {
			if (candies_[x][y]->getPower() == 3 && candies_[x][y]->getUsed() == 0) {
				count += activatePower(x, y);
			}
		}
	}
	//création de super bonbons:
	//création de disco:
	for (int x = 0; x < candies_.size(); x++) {
		for (int y = 0; y < candies_[x].size(); y++) {
			const std::vector<int > bomb = checkBomb(x, y);
			if ((bomb[0] != -1)) {
				setPower(4, bomb[0], bomb[1]);
				count += bomb[2];
			}
		}
	}
	//création de sachets:
	for (int x = 0; x < candies_.size(); x++) {
		for (int y = 0; y < candies_[x].size(); y++) {
			const std::vector<int > packedup = checkPackedUp(x, y);
			if ((packedup[0] != -1) && not(candies_[packedup[0]][packedup[1]]->getnewPower()) && candies_[packedup[0]][packedup[1]]->getPower() <3) {
				setPower(3, packedup[0], packedup[1]);
			}
		}
	}
	//création de bonbons rayé verticalement:
	for (int x = 0; x < candies_.size(); x++) {
		for (int y = 0; y < candies_[x].size(); y++) {
			const std::vector<int > line4 = check4line(combo, x, y, posx1, posy1, posx2, posy2);
			if ((line4[0] != -1) && not(candies_[line4[0]][line4[1]]->getnewPower()) && candies_[line4[0]][line4[1]]->getPower() < 1) {
				setPower(2, line4[0], line4[1]);
			}
		}
	}
	//création de bonbons rayés horizontalement:
	for (int x = 0; x < candies_.size(); x++) {
		for (int y = 0; y < candies_[x].size(); y++) {
			const std::vector<int > Column4 = check4Column(combo, x, y, posx1, posy1, posx2, posy2);
			if ((Column4[0] != -1) && not(candies_[Column4[0]][Column4[1]]->getnewPower()) && candies_[Column4[0]][Column4[1]]->getPower() < 1) {
				setPower(1, Column4[0], Column4[1]);
			}
		}
	}
	//utilisation des bonbons étant dans des combinaisons:
	for (int x = 0; x < candies_.size(); x++) {
		for (int y = 0; y < candies_[x].size(); y++) {
			if ((checkLine(candies_[x][y]->getType(), x, y))
				|| (checkCol(candies_[x][y]->getType(), x, y))
				|| ((candies_[x][y]->getPower() == 4) && (((x == posx1) && (y == posy1)) || ((x == posx2) && (y == posy2))) && (candies_[x][y]->getType() != 999))) {
				count += activatePower(x, y);
			}
		}
	}
	//suppression des bonbons utilisés:
	for (int x = 0; x < candies_.size(); x++) {
		for (int y = 0; y < candies_[x].size(); y++) {
			int used = candies_[x][y]->getUsed();
			if(used==1 && !candies_[x][y]->getnewPower()){
				deleteCandy(x,y);
			}
		}
	}
	//remise à faux des newPower_ de chaque bonbons, car le tour de rafraichissement est fini:
	for (int x = 0; x < candies_.size(); x++) {
		for (int y = 0; y < candies_[x].size(); y++) {
			candies_[x][y]->setnewPower(false);
		}
	}
	return count;
}

bool Grid::isDeadEnd()
{
	/*
	méthode vérifiant si un coup est possible, en utilisant checkCombinaison avec le bonbon à la droite et celui en dessous de chaque bonbon
	*/
	for (int x = 0; x < candies_.size(); x++) {
		for (int y = 0; y < candies_[x].size(); y++) {
			if (((x + 1 < candies_.size()) && (checkCombinaison(x, y, x + 1, y)))
				|| ((y + 1 < candies_[x].size()) && (checkCombinaison(x, y, x, y + 1)))) {
				return false;
			}
		}
	}
	return true;
}

void Grid::randomize()
{
	/*
	Cette méthode mélange la grille
	*/
	//parcours de la grille:
	for (int x = 0; x < candies_.size(); x++) {
		for (int y = 0; y < candies_[x].size(); y++) {
			int nx = rand() % candies_.size(); //calcul d'un indice de colonne aléatoire
			int ny = rand() % candies_[x].size(); //calcul d'un indice de ligne aléatoire
			//échange de bonbons avec une position aléatoire:
			Candy* temp = candies_[x][y];
			candies_[x][y] = candies_[nx][ny];
			candies_[nx][ny] = temp;
		}
	}
}

int Grid::activatePower( int x, int y)
{
	/*
	Cette méthode active le pouvoir du bonbon d'indices x et y, si ce n'est pas un super bonbon, le bonbon se supprime.
	Cette méthode renvoie les nombre de points à gagner selon les bonbons détruits.
	Des appels récursifs sont faits.
	*/
	//initialisation des variables:
	unsigned int cpt = 0; //compteur pour les points
	int power = candies_[x][y]->getPower();
	//si le bonbon vient d'obtenir un pouvoir ou s'il est déja utilisé au maximum, ne rien faire:
	if (candies_[x][y]->getnewPower() || (candies_[x][y]->getUsed() == 1)) {
		return 0;
	}
	//sinon activer le pouvoir et donner les points:
	else {
		multiplicator_ += 3;//incrementation du multiplicateur (plus on détruit de bonbons en un coup, plus on gagne de points)
		switch (power)
		{
		case 0://bonbon sans super pouvoir
			candies_[x][y]->use();
			return multiplicator_; //multiplicateur*1.
			break;
		case 1: //rayure horizontale
			candies_[x][y]->use();
			for (int i = 0; i < candies_.size(); i++)
			{
				cpt+=activatePower(i, y);
			}
			return (cpt+multiplicator_);
			break;
		case 2://rayure verticale
			candies_[x][y]->use();
			for (int j = 0; j < candies_[x].size(); j++)
			{
				cpt += activatePower(x, j);
			}
			return (cpt+multiplicator_);
			break;
		case 3://sachet
			candies_[x][y]->use();
			if (candies_[x][y]->getUsed()!=1)
			{
				candies_[x][y]->setnewPower(true);
			}
			for (int i = x - 1; i < x + 2; i++)
			{
				for (int j = y - 1; j < y + 2; j++)
				{
					if (i > -1 && i<candies_.size() && j>-1 && j < candies_[x].size())
					{
						cpt += activatePower(i, j);
					}
				}
			}
			return (cpt+multiplicator_);
			break;
		//les disco sont utilisés qu'en cas d'intéractions.
		default:
			return 0;
			break;
		}
	}
}

std::vector<int> Grid::checkBomb(int posx, int posy)
{
	/*
	cette méthode vérifie si un bonbon doit se transformer en disco ou non:
	*/
	//initialisation des variables:
	std::vector<int> r;//vecteur donnant la position(indices) du bonbon devant etre transformé (-1 s'il n'y en a pas)
	int cpt = 0;//compteur donnant les nombre de bonbon dans la combinaison (pour savoir si il y'en a 5)
	int count = 0; //compteur donnant les nombre de points donnés par la combinaison
	//on vérifie la ligne du bonbon d'indices posx,posy:
	for (int i = posx; i <= posx + 4; i++)
	{
		if (i < candies_.size()) {
			if ((candies_[i][posy]->getType() == candies_[posx][posy]->getType()) && not(candies_[i][posy]->getnewPower())) {
				cpt++;
				if (cpt == 5) {
					r.push_back(posx+2);
					r.push_back(posy);
				}
			}
		}
	}
	//on supprime la combinaison(utile car le bonbon du milieu a changé de type):
	if (cpt == 5) {
		candies_[posx + 2][posy]->setnewPower(true);
		for (int i = posx; i <= posx+4 ; i++)
		{
			if (i != posx + 2) {
				count += activatePower(i, posy);
			}
		}
	}
	//on vérifie la colonne du bonbon d'indices posx,posy:
	cpt = 0;
	for (int i = posy; i <= posy + 4; i++)
	{
		if (i < candies_[posx].size()) {
			if ((candies_[posx][i]->getType() == candies_[posx][posy]->getType()) && not(candies_[posx][i]->getnewPower())) {
				cpt++;
				if (cpt == 5) {
					r.push_back(posx);
					r.push_back(posy+2);
				}
			}
		}
	}
	//on supprime la combinaison(utile car le bonbon du milieu a changé de type):
	if (cpt == 5) {
		for (int i = posy; i <= posy + 4; i++)
		{
			candies_[posx + 2][posy]->setnewPower(true);
			if (i != posy + 2) {
				count += activatePower(posx, i);
			}
		}
	}
	//s'i non trouvé:'il n'y en a pas:
	if (r.size() == 0) {
		r.push_back(-1);
	}
	else {
		r.push_back(count); //on renvoie les points donnés par la combinaison
	}
	return r;
}

std::vector<int> Grid::checkPackedUp(int posx, int posy)
{
	/*
	Cette méthode vérifie si le bonbon d'indice posx,posy doit devenir un sachet ou non. 
	*/
	//initialisation des variables:
	std::vector<int> r;
	bool line=checkLine(candies_[posx][posy]->getType(),posx,posy);
	bool row=checkCol(candies_[posx][posy]->getType(), posx, posy);
	//réponse selon les booléens:
	if (line && row) {
		r.push_back(posx);
		r.push_back(posy);
	}
	else {
		r.push_back(-1);
	}
	return r;
}

std::vector<int> Grid::check4line(bool combo, int posx, int posy, int posx1, int posy1, int posx2, int posy2)
{
	std::vector<int> r;
	int cpt = 0;
	if (combo) {
		for (int i = posx; i <= posx + 3; i++)
		{
			if (i < candies_.size()) {
				if ((candies_[i][posy]->getType() == candies_[posx][posy]->getType()) && not(candies_[i][posy]->getnewPower())) {
					cpt++;
					if (cpt == 4) {
						r.push_back(posx+1);
						r.push_back(posy);
					}
				}
			}
		}
	}
	else {
		for (int i = posx; i <= posx + 3; i++)
		{
			if (i < candies_.size()) {
				if (candies_[i][posy]->getType() == candies_[posx][posy]->getType()) {
					cpt++;
					if (cpt == 4) {
						if ((candies_[posx1][posy1]->getType() == candies_[posx][posy]->getType()) && not(candies_[i][posy]->getnewPower())) {
							r.push_back(posx1);
							r.push_back(posy1);
						}
						else {
							r.push_back(posx2);
							r.push_back(posy2);
						}
					}
				}
			}
		}
	}
	if (r.size() == 0) {
		r.push_back(-1);
	}
	return r;
}

std::vector<int> Grid::check4Column(bool combo, int posx, int posy, int posx1, int posy1, int posx2, int posy2)
{
	std::vector<int> r;
	int cpt = 0;
	if (combo) {
		for (int i = posy; i <= posy + 3; i++)
		{
			if (i < candies_[posx].size()) {
				if ((candies_[posx][i]->getType() == candies_[posx][posy]->getType()) && not(candies_[posx][i]->getnewPower())) {
					cpt++;
					if (cpt == 4) {
						r.push_back(posx);
						r.push_back(posy+1);
					}
				}
			}
		}
	}
	else {
		for (int i = posy; i <= posy + 3; i++)
		{
			if (i < candies_[posx].size()) {
				if ((candies_[posx][i]->getType() == candies_[posx][posy]->getType()) && not(candies_[posx][i]->getnewPower())) {
					cpt++;
					if (cpt == 4) {
						if (candies_[posx1][posy1]->getType() == candies_[posx][posy]->getType()) {
							r.push_back(posx1);
							r.push_back(posy1);
						}
						else {
							r.push_back(posx2);
							r.push_back(posy2);
						}
					}
				}
			}
		}
	}
	if (r.size() == 0) {
		r.push_back(-1);
	}
	return r;
}

void Grid::setPower(int power,int i,int j)
{
	/*
	Cette fonction sert à changer le pouvoir d'un bonbon
	*/
	//intialisation des variables:
	Vector2f pos = candies_[i][j]->getPosition(); //position
	int type = candies_[i][j]->getType();//type
	//affectation du pouvoir(power) par allocation dynamique:
	switch (power)
	{
	case 4:
		delete candies_[i][j];
		candies_[i][j] = new Disco(pos.x, pos.y);
		break;
	case 3:
		delete candies_[i][j];
		candies_[i][j] = new Pack(type,pos.x, pos.y);
		break;
	case 2:
		delete candies_[i][j];
		candies_[i][j] = new VerticalScratch(type, pos.x, pos.y);
		break;
	case 1:
		delete candies_[i][j];
		candies_[i][j] = new HorizontalScratch(type, pos.x, pos.y);
		break;
	case 0:
		delete candies_[i][j];
		candies_[i][j] = new Candy(type, pos.x, pos.y);
		break;
	default:
		break;
	}
}

int Grid::interaction(int posx1, int posy1, int posx2, int posy2)
{
	/*
	Gestion des interactions : lorsqu'on échange deux super bonbons (bonbons à pouvoir) entre eux ou une disco avec un bonbon normal.
	active des "super super pouovirs"
	renvoie le nombre de points gagnés
	*/
	//initialisation des variables:
	int cpt = 0;
	int pow1=candies_[posx1][posy1]->getPower();
	int pow2 = candies_[posx2][posy2]->getPower();
	int type1 = candies_[posx1][posy1]->getType();
	int type2 = candies_[posx2][posy2]->getType();
	candies_[posx1][posy1]->setnewPower(false);
	candies_[posx2][posy2]->setnewPower(false);
	//"super super pouvoirs":
	switch (pow1)
	{
	//si le bonbon n°1 est une disco:
	case 4:
		//si le bonbon n°2 est une disco: intéraction disco/disco, détruire tout les bonbons: 
		candies_[posx1][posy1]->use();
		if (pow2 == 4) {
			candies_[posx2][posy2]->use();
			for (int i = 0; i < candies_.size(); i++)
			{
				for (int j = 0; j < candies_[i].size(); j++)
				{
					cpt += activatePower(i, j);
				}
			}
		}
		//intéraction sachet/disco, si le bonbon a un pouvoir prioritaire par rapport aux autres bonbons du même type, leur mettre le même pouvoir puis les détruire:
		else if (pow2 == 3) {
			for (int i = 0; i < candies_.size(); i++)
			{
				for (int j = 0; j < candies_[i].size(); j++)
				{
					if (candies_[i][j]->getType() == type2 && candies_[i][j]->getPower()<pow2) { //le pouvoir 3 est prioritaire sur les pouvoirs 0,1 et 2
						setPower(pow2, i, j);
						candies_[i][j]->setnewPower(false);
					}
				}
			}
			for (int i = 0; i < candies_.size(); i++)
			{
				for (int j = 0; j < candies_[i].size(); j++)
				{
					if (candies_[i][j]->getType() == type2) {
						cpt += activatePower(i, j);
					}
				}
			}
		}
		//intéraction disco/rayure, si le bonbon a un pouvoir prioritaire par rapport aux autres bonbons du même type, leur mettre le même pouvoir puis les détruire:
		else {
			for (int i = 0; i < candies_.size(); i++)
			{
				for (int j = 0; j < candies_[i].size(); j++)
				{
					if (candies_[i][j]->getType() == type2 && candies_[i][j]->getPower() == 0) { //les rayures (pouvoir 1 et 2) ne sont prioritaires que sur les bonbons n'ayant pas de pouvoirs
						setPower(pow2, i, j);
						candies_[i][j]->setnewPower(false);
					}
				}
			}
			for (int i = 0; i < candies_.size(); i++)
			{
				for (int j = 0; j < candies_[i].size(); j++)
				{
					if(candies_[i][j]->getType() == type2)
					{
						cpt += activatePower(i, j);
					}
				}
			}
		}
		break;
	//si le bonbon n°1 est un sachet:
	case 3:
		//intéraction sachet/disco:
		if (pow2 == 4) {
			candies_[posx2][posy2]->use();
			for (int i = 0; i < candies_.size(); i++)
			{
				for (int j = 0; j < candies_[i].size(); j++)
				{
					if (candies_[i][j]->getType() == type1) {
						setPower(pow1, i, j);
						candies_[i][j]->setnewPower(false);
					}
				}
			}
			for (int i = 0; i < candies_.size(); i++)
			{
				for (int j = 0; j < candies_[i].size(); j++)
				{
					if (candies_[i][j]->getType() == type1) {
						cpt += activatePower(i, j);
					}
				}
			}
		}
		//interaction sachet/sachet, si l'on échange deux sachets, cela fait une double explosion, supprimant les bonbons dans un rayons de 2 lignes et colonnes:
		else if (pow2 == 3) {
			for (int i = 0; i < 2; i++)
			{
				candies_[posx1][posy1]->use();
				candies_[posx2][posy2]->use();
				for (int i = posx1 - 2; i < posx1 + 3; i++)
				{
					for (int j = posy1 - 2; j < posy1 + 3; j++)
					{
						if (i < candies_.size() && j < candies_[i].size())
						{
							if (posx1 != i || posy1 != j)
							{
								if(posx2!=i || posy2!=j)
								{
									cpt += activatePower(i, j);
								}
							}
						}
					}
				}
			}
			for (int i = 0; i < 2; i++)
			{
				candies_[posx1][posy1]->use();
				candies_[posx2][posy2]->use();
				for (int i = posx2 - 2; i < posx2 + 3; i++)
				{
					for (int j = posy2 - 2; j < posy2 + 3; j++)
					{
						if (i < candies_.size() && j < candies_[i].size())
						{
							if (posx1 != i || posy1 != j)
							{
								if (posx2 != i || posy2 != j)
								{
									cpt += activatePower(i, j);
								}
							}
						}
					}
				}
			}
		}
		//sinon, intéraction sachet/rayure, cela supprime 3 colonnes ou trois lignes (selon le sens de la rayure):
		else if (pow2 != 0) {
			for (int i = posx1-1; i < posx1+2; i++)
			{
				for (int j = posy1 - 1; j < posy1 + 2; j++)
				{
					if(i<candies_.size() && j<candies_[i].size())
					{
						if(posx1!=i && posy1!=j)
						{
							setPower(pow2, i, j);
							candies_[i][j]->setnewPower(false);
							if (pow2 == 3) {
								cpt += activatePower(i, j);
							}
						}
					}
				}
			}
			cpt+=activatePower(posx1, posy1);
		}
		break;
	//si le bonbon n°1 est une rayure verticale:
	case 2:
		//intéraction rayure/disco:
		if (pow2 == 4) {
			candies_[posx2][posy2]->use();
			for (int i = 0; i < candies_.size(); i++)
			{
				for (int j = 0; j < candies_[i].size(); j++)
				{
					if (candies_[i][j]->getType() == type1) {
						setPower(pow1, i, j);
						candies_[i][j]->setnewPower(false);
					}
				}
			}
			for (int i = 0; i < candies_.size(); i++)
			{
				for (int j = 0; j < candies_[i].size(); j++)
				{
					if (candies_[i][j]->getType() == type1) {
						cpt += activatePower(i, j);
					}
				}
			}
		}
		//intéraction rayure/sachet:
		else if (pow2 == 3) {
			for (int i = posx1 - 1; i < posx1 + 2; i++)
			{
				for (int j = posy1 - 1; j < posy1 + 2; j++)
				{
					if (i < candies_.size() && j < candies_[i].size())
					{
						if (posx1 != i && posy1 != j)
						{
							setPower(pow1, i, j);
							candies_[i][j]->setnewPower(false);
							cpt += activatePower(i, j);
						}
					}
				}
			}
			cpt += activatePower(posx1, posy1);
		}
		//intéraction rayure/rayure, les bonbons sont détruits sur une ligne et une colonne:
		else if (pow2 != 0) {
			setPower(1,posx2, posy2);
			candies_[posx2][posy2]->setnewPower(false);
			cpt+=activatePower(posx1, posy1);
			cpt+=activatePower(posx2, posy2);
		}
		break;
	//si le bonbon n°1 est une rayure horizontale:
	case 1:
		//intéraction rayure/disco:
		if (pow2 == 4) {
			candies_[posx2][posy2]->use();
			for (int i = 0; i < candies_.size(); i++)
			{
				for (int j = 0; j < candies_[i].size(); j++)
				{
					if (candies_[i][j]->getType() == type1) {
						setPower(pow1, i, j);
						candies_[i][j]->setnewPower(false);
					}
				}
			}
			for (int i = 0; i < candies_.size(); i++)
			{
				for (int j = 0; j < candies_[i].size(); j++)
				{
					if (candies_[i][j]->getType() == type1) {
						cpt += activatePower(i, j);
					}
				}
			}
		}
		//intéraction sachet/rayure:
		else if (pow2 == 3) {
			for (int i = posx1 - 1; i < posx1 + 2; i++)
			{
				for (int j = posy1 - 1; j < posy1 + 2; j++)
				{
					if (i < candies_.size() && j < candies_[i].size())
					{
						if (posx1 != i && posy1 != j)
						{
							setPower(pow1, i, j);
							candies_[i][j]->setnewPower(false);
							cpt += activatePower(i, j);
						}
					}
				}
			}
			cpt += activatePower(posx1, posy1);
		}
		//intéraction rayure/rayure:
		else if (pow2 != 0) {
			setPower(2, posx2, posy2);
			candies_[posx2][posy2]->setnewPower(false);
			cpt+=activatePower(posx1, posy1);
			cpt+=activatePower(posx2, posy2);
		}
		break;
	//si le bonbon n°1 n'a pas de pouvoir mais que l'autre est une disco:
	case 0:
		if (pow2 == 4) {
			candies_[posx2][posy2]->use();
			for (int i = 0; i < candies_.size(); i++)
			{
				for (int j = 0; j < candies_[i].size(); j++)
				{
					if (candies_[i][j]->getType() == type1)
					{
						cpt += activatePower(i, j);
					}
				}
			}
		}
		break;
	default:
		break;
	}
	return cpt;
}

void Grid::save(std::ofstream& ofs) const
{
	/*
	Sauvegarde de la grille
	*/
	candies_[0][0]->resetTexture();// mise de loaded_ à false dans le textureManager pour gérer les changement des graphicSet
	//sauvegarde du type de chaque bonbon:
	for (int i = 0; i < candies_.size(); i++)
	{
		for (int j = 0; j < candies_[i].size(); j++)
		{
			ofs << candies_[i][j]->getType()<<std::endl;
		}
	}
	//sauvegarde du pouvoir de chaque bonbon:
	for (int i = 0; i < candies_.size(); i++)
	{
		for (int j = 0; j < candies_[i].size(); j++)
		{
			ofs << candies_[i][j]->getPower() << std::endl;
		}
	}
}

void Grid::load(std::ifstream& ifs)
{
	/*
	Chargement de la grille
	*/
	//initialisation des variables utiles:
	int type;
	int power;
	//mise en place du type:
	for (int i = 0; i < candies_.size(); i++)
	{
		for (int j = 0; j < candies_[i].size(); j++)
		{
			ifs >> type;
			if( type!=666)
			{
				candies_[i][j]->setType(type);
			}
			else {
				setPower(4, i, j);
			}
		}
	}
	//mise en place du pouvoir:
	for (int i = 0; i < candies_.size(); i++)
	{
		for (int j = 0; j < candies_[i].size(); j++)
		{
			ifs >> power;
			setPower(power,i,j);
		}
	}
}

void Grid::reloadTextures()
{
	//rechargement de la texture de chaque bonbon:
	for (int i = 0; i < candies_.size(); i++)
	{
		for (int j = 0; j < candies_[i].size(); j++)
		{
			candies_[i][j]->reloadTexture();
		}
	}
}
