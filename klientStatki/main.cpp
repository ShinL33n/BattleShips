#include "ClientNetwork.h"
#include <iostream>
#include <cstring>

int main(int argc, char *argv[])
{
    //Zmienne dla adresu servera
    int port;
	int ipa;

	//Informacje dla klienta jak uruchomic program
	for (int i = 0; i < argc; ++i)
	{
		std::cout << argv[i] << " ";
		//jezeli sproboje uruchomic program bez argumentow to mu to wyskoczy
		if (argc == 1) std::cout << "\nusage: klientStatki [-i ip_address] [-p port]" << "\n";

		//porownanie argumentow funckja strcmp() czyli string comparison
		if (!strcmp(argv[i], "-p"))
		{
			port = atoi(argv[i+1]);
		}
		if (!strcmp(argv[i], "-i"))
		{
			ipa = i + 1;
		}
	}

	//laczenie z serverem testowo localhost:1999
	if (argc >= 4)
	{
        // Inicjalizacja klienta-sieciowego
		ClientNetwork client_network;
		client_network.Connect(argv[ipa], port);
		client_network.Run();

		//Stworzenie okna
		sf::RenderWindow* window = new sf::RenderWindow(sf::VideoMode(1900, 1000), "Battleships");
        window->setFramerateLimit(30);

        //Inicjalizacja Plansz
        Field* board = new Field;


        //Petal gry
        while (window->isOpen())
        {

            if(client_network.restartGame == true)
            {
                std::cout << "Przygotowuje restart planszy!" << std::endl;
                client_network.statusCode = 0;
                client_network.ktoTeraz = 0;
                client_network.GameIsReady = 0;
                client_network.X = 0, client_network.Y=10;
                client_network.restartGame = 0;

                board->reset();
            }


            //Network inicjalizacja mapki
            client_network.IniBoardToServer(board);

            //Update
            board->updateInput(window);

            //update playerShot
            client_network.updatePlayerShot(board, window);

            //Draw
            board->draw(window);

             //Check Wyniki
             client_network.restartGame = client_network.Endgame();
        }
	}

    return 0;
}
