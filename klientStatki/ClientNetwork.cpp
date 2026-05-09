#include "ClientNetwork.h"

ClientNetwork::ClientNetwork()
{
	std::cout << "client started\n";
}

void ClientNetwork::Connect(const char *address, unsigned short port)
{
	if(socket.connect(address, port) != sf::Socket::Done)
	{
		std::cout << "Could not connect to the server\n";
	}
	else {
		isConnected = true;
		std::cout << "Connected to the server\n";
	}
}

void ClientNetwork::ReceivePackets(sf::TcpSocket *socket)
{
	while(true)
	{
		if(socket->receive(last_packet) == sf::Socket::Done)
        {
            if(ktoTeraz == 0)
            {
                last_packet >> this->ktoTeraz >> this->trafienie >> this->X >> this->Y >> this->statusCode;
                //std::cout << "X: " << X << " Y: " << Y << std::endl;
            }
            else
            {
               last_packet >> this->ktoTeraz >> this->trafienie  >> this->statusCode;
                //std::cout << "X: " << X << " Y: " << Y << std::endl;
            }

            //Debug
            //std::cout << "KtoTeraz? " << ktoTeraz << " " << "Trafienie? " << trafienie <<std::endl;
        }

		std::this_thread::sleep_for((std::chrono::milliseconds)100);
	}
}

void ClientNetwork::SendPacket(sf::Packet &packet)
{
	if (packet.getDataSize() > 0 && socket.send(packet) != sf::Socket::Done) {
		std::cout << "Could not send packet\n";
	}
}

void ClientNetwork::IniBoardToServer(Field* board)
{

        if(board->playerIsReady == true)
        {
            //Debug
            std::cout << board->playerIsReady;
            board->playerIsReady = false;

            packet << lobbyCode;
            SendPacket(packet);
            packet.clear();

            for(int i=0;i < 10; i++)
            {
                for(int j=0;j < 10; j++)
                {
                    packet << board->playerField[i][j];
                }
            }

            SendPacket(packet);
            packet.clear();

            GameIsReady = true;
            //std::cout << "koniec";
        }
}

void  ClientNetwork::updatePlayerShot(Field* board, sf::RenderWindow* window)
{
    if(GameIsReady == true)
    {
        if(ktoTeraz == 1)
        {
            board->colorBox[1].setOutlineColor(sf::Color(45, 215, 15));
            board->textCode = 3;

            if(!(*board->clickedShot))
            {
                board->setPlayerShot(window);

                //std::cout << *board.clickedShot << std::endl;

                if(*board->clickedShot)
                {
                    //std::cout << ktoTeraz << std::endl;
                    if(board->WasShooted(board->playerShot))
                    {
                        packet.clear();
                        packet << board->playerShot.x <<  board->playerShot.y;
                        SendPacket(packet);
                        packet.clear();

                        //Dodanie strzalu do tablicy oddanych strzalow
                        board->playerDoneShots.push_back(board->playerShot);


                        *board->clickedShot = false;

                        //Trzeba poczekac chwilke na dane..
                        //to jest ogolnie do zmiany ale narazie dziala
                        //Albo bedzie trzeba zmniejszyc sleep_for w drugim watku
                        std::this_thread::sleep_for((std::chrono::milliseconds)100);

                        std::cout << "X: " << X << " Y: " << Y << " kt: " << ktoTeraz<<std::endl;
                        if(ktoTeraz == 0)
                        {
                            updatePlayerMesh(board);
                        }

                        //Update w przypadku trafienia
                        if(trafienie == true)
                        {
                            board->enemyMesh[board->playerShot.x][board->playerShot.y]->setFillColor(sf::Color(255,0,0));
                        }
                        else
                        {
                            board->enemyMesh[board->playerShot.x][board->playerShot.y]->setFillColor(sf::Color(55, 47, 106));
                        }
                        trafienie = false;
                    }

                }
            }
        }
        else
        {
            board->colorBox[1].setOutlineColor(sf::Color::Red);
            //board->textCode = 4;
        }

        updatePlayerMesh(board);
    }
}


void ClientNetwork::updatePlayerMesh(Field* board)
{
    //std::cout << "X: " << X << " Y: " << Y << " MAP: " << board.playerField[this->X][this->Y] <<std::endl;

        if(trafienie == 1)
        {
            //board->playerMesh[this->X][this->Y]->setFillColor(sf::Color(255,0,0,255));
            board->playerMesh[this->X][this->Y]->setTexture(board->boom);
        }

        if(trafienie == 0)
        {
            //board->playerMesh[this->X][this->Y]->setFillColor(sf::Color(55, 47, 106, 255));
            board->playerMesh[this->X][this->Y]->setTexture(board->miss);
        }

}

bool ClientNetwork::Endgame()
{
    //status code == 0, Unknow

    //Wygral gracz 1
    if(statusCode == 1)
    {
        if(ktoTeraz == 1)
        {
            std::cout << "Wygrales!" << std::endl;
        }
        else
        {
            std::cout << "Przegrales!" << std::endl;
        }

        return 1;
    }

    //Wygral gracz 2
    if(statusCode == 2)
    {
        if(ktoTeraz == 1)
        {
            std::cout << "Wygrales!" << std::endl;
        }
        else
        {
            std::cout << "Przegrales!" << std::endl;
        }


            return 1;
    }

    return 0;
}

void ClientNetwork::Run()
{
	std::thread reception_thred(&ClientNetwork::ReceivePackets, this ,&socket);

	reception_thred.detach();

}
