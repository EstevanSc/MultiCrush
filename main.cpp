#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>
#include <memory>
using namespace sf;
#include "UI/TitleScreen.h"

int main(int argc, char* argv[]) {
	//initialisation de la seed pour l'aléatoire:
	srand(static_cast<unsigned int>(time(NULL)));
	//création de la fenêtre:
	RenderWindow window(VideoMode(960,540), "Multi Crush", Style::Titlebar | Style::Close | Style::Resize);
	//mise en place d'une framerateLimit pour les animation:
	window.setFramerateLimit(100);
	//création du menu Principal:
	std::unique_ptr<TitleScreen> titleScreen = std::make_unique<TitleScreen>((Vector2f)window.getView().getSize());
	//utilisation du menu principal:
	titleScreen->use(window);
	return 0;
}

#ifdef _WIN32
#include <windows.h>
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
	return main(__argc, __argv);
}
#endif