#include "ServerNetwork.h"

ServerNetwork::ServerNetwork()
{
    port = 1999;
    listener.listen(port);
    selector.add(listener);
    licznik_graczy = 0;
    std::cout << "Server created on port: " << port << "\n";
}

void ServerNetwork::Run()
{
    while(true)
    {
        if (selector.wait())
        {
            // Test the listener
            if (selector.isReady(listener))
            {
                ManageNewConnections();
                std::cout << "number of connections: "<< clients.size() <<std::endl;
            }
            else
            {
                ManagePackets();

                if(licznik_graczy == 2)
                {
                    //Start nowej gry w dodatkowym watku
                    //std::thread newGame(ServerNetwork::RunGame,this , players[0], players[1]);

                    threads.push_back(std::move(std::thread(ServerNetwork::RunGame,this ,players[0],players[1])));

                    for(size_t i = 0; i < threads.size();i++)
                    {
                        if(threads[i].joinable())
                        {
                            std::cout << "Thread nr: " << i << " is available to run! " <<std::endl;

                            threads[i].detach();

                            std::cout << "Number of threads stored:  " << threads.size() <<std::endl;

                        }
                        else
                        {
                            std::cout << "Thread nr: " << i << " is NOT available to run! " <<std::endl;
                        }
                    }

                    licznik_graczy = 0;
                }
            }
        }
    }
}

void ServerNetwork::ManageNewConnections()
{
    // Create new socket
    sf::TcpSocket* client = new sf::TcpSocket;

    if (listener.accept(*client) == sf::Socket::Done)
    {
        std::cout << "\nNew connection received from " << client->getRemoteAddress() << ":" << client->getRemotePort() << std::endl;

        client->setBlocking(false);

        clients.push_back(client);

        selector.add(*client);

    }
    else
    {
        // Error
        delete client;
    }
}

void ServerNetwork::DisconnectClient(sf::TcpSocket* socket_pointer, size_t position)
{
	std::cout << "\n" << "Client " << socket_pointer->getRemoteAddress() << ":"
            << socket_pointer->getRemotePort() << " disconnected, removing "
            << &socket_pointer;

    selector.remove(*socket_pointer);
	socket_pointer->disconnect();
	delete(socket_pointer);
	clients.erase(clients.begin() + position);
	std::cout << clients.size();
}

void ServerNetwork::ManagePackets()
{
		for (size_t iterator = 0; iterator < clients.size(); iterator++)
        {
            ReceivePacket(clients[iterator], iterator);
		}

		std::this_thread::sleep_for((std::chrono::milliseconds)100);
}

void ServerNetwork::ReceivePacket(sf::TcpSocket* client, size_t iterator)
{
	sf::Packet packet;
	if(client->receive(packet) == sf::Socket::Disconnected)
    {
		DisconnectClient(client, iterator);
	}
	else
	{
		if(packet.getDataSize() > 0)
        {
            //std::string message = "Pewien Gracz szuka przeciwnika!";
            // 0 or 1
            bool lobbyCode;
            packet >> lobbyCode;
            packet.clear();

            if(lobbyCode == 1)
            {
                players[licznik_graczy] = client;

                for (size_t it = 0; it < clients.size(); it++)
                {
                    if(clients[it] == client) clients.erase(clients.begin() + it);
                }

                if(licznik_graczy < 2) licznik_graczy++;
            }
               // packet << message;
               // BroadcastPacket(packet, client->getRemoteAddress().toString(), client->getRemotePort());
		}
	}
}

void ServerNetwork::BroadcastPacket(sf::Packet & packet, sf::IpAddress exclude_address, unsigned short port)
{
	for (size_t iterator = 0; iterator < clients.size(); iterator++) {
		sf::TcpSocket* client = clients[iterator];
		if (client->getRemoteAddress() != exclude_address || client->getRemotePort() != port) {
			if (client->send(packet) != sf::Socket::Done) {
				std::cout << "Could not send packet on broadcast";
			}
		}
	}
}
// INGAME COMMUNICATION
void ServerNetwork::SendGamePacket(sf::Packet& packet, sf::TcpSocket* client)
{
    if(client->send(packet) != sf::Socket::Done)
    {
        std::cout << "Could not send packet in game privately";
    }
}

// GAME FUNCTIONS
void ServerNetwork::RunGame(sf::TcpSocket* player1, sf::TcpSocket* player2)
{
    std::cout << "ROZPOCZYNAM NOWA GRE! " << std::endl;
    bool active = true;
    // Unknow/ Win_P1/win_P2: 0/1/2
    short statusCode = 0;
    // 0 not you 1 you
    bool ktoTeraz = 1;
    short round = 0;

    bool p1_arr[10][10];
    bool p2_arr[10][10];

    int p1_ships = 23;
    int p2_ships = 23;


    int X;
    int Y;
    sf::Vector2i lastShot;
    bool trafienie = false;

    sf::TcpSocket* client;
    sf::TcpSocket* enemy;

    sf::Packet packet;

    //Przygotowanie tablic p1/p2_arr
    if(player1->receive(packet) == sf::Socket::Disconnected)
        {
            std::cout << "utracono polaczenie z graczem 1" << std::endl;

            std::this_thread::sleep_for((std::chrono::milliseconds)3000);
            active=false;
        }
        else
        {
            if(packet.getDataSize() > 0)
            {
                 for(int i=0;i < 10; i++)
                 {
                    for(int j=0;j < 10; j++)
                    {
                        packet >> p1_arr[i][j];
                        std::cout << p1_arr[i][j];
                    }
                    std::cout << std::endl;
                 }
            std::cout << std::endl;
            }
        }

        packet.clear();

        if(player2->receive(packet) == sf::Socket::Disconnected)
        {
            std::cout << "utracono polaczenie z graczem 2" << std::endl;

            std::this_thread::sleep_for((std::chrono::milliseconds)3000);
            active=false;
        }
        else
        {
            if(packet.getDataSize() > 0)
            {
                 for(int i=0;i < 10; i++)
                 {
                    for(int j=0;j < 10; j++)
                    {
                        packet >> p2_arr[i][j];
                        std::cout << p2_arr[i][j];
                    }
                    std::cout << std::endl;
                 }
            std::cout << std::endl;
            }
        }

    packet.clear();
    //Wyslanie graczom ich kolejki
    packet << ktoTeraz;
    SendGamePacket(packet, player1);
    packet.clear();

    ktoTeraz = 0;
    packet << ktoTeraz;
    SendGamePacket(packet, player2);
    packet.clear();

    //Petla gry
    while(active==true)
    {
        if(round % 2 == 0)
        {
            client = player1;
            enemy = player2;
        }
        else
        {
            client = player2;
            enemy = player1;
        }

        if(client->receive(packet) == sf::Socket::Disconnected)
        {
            std::cout << "utracono polaczenie z klientem" << std::endl;

            std::this_thread::sleep_for((std::chrono::milliseconds)3000);
            active=false;
        }
        else
        {
            if(packet.getDataSize() > 0)
            {
                //std::cout << "Runda: " << round << std::endl;

                packet >> X >> Y;
                lastShot = sf::Vector2i(X, Y);
                packet.clear();

                if(round % 2 == 0)
                {

                    if(p2_arr[lastShot.x][lastShot.y] == 1)
                    {
                        trafienie = true;
                        //std::cout << "GRACZ 1 TRAFIL!" << std::endl;

                        p2_arr[lastShot.x][lastShot.y] = 0;

                        p2_ships --;

                        if(p2_ships <= 0)
                        {
                            active = false;
                            statusCode = 1;
                            std::cout << "GRACZ 1 WYGRAL!" << std::endl;

                        }

                        ktoTeraz = 1;

                    }
                    else
                    {
                        //std::cout << "GRACZ 1 SPUDLOWAL!" << std::endl;
                        trafienie = false;
                        ktoTeraz = 0;
                    }


                }
                else
                {
                    if(p1_arr[lastShot.x][lastShot.y] == 1)
                    {
                        trafienie = true;
                        //std::cout << "GRACZ 2 TRAFIL!" << std::endl;

                        p1_arr[lastShot.x][lastShot.y] = 0;

                        p1_ships --;

                        if(p1_ships <= 0)
                        {
                            active = false;
                            statusCode = 2;
                            std::cout << "GRACZ 2 WYGRAL!" << std::endl;
                        }

                        ktoTeraz = 1;
                    }
                    else
                    {
                        //std::cout << "GRACZ 2 SPUDLOWAL!" << std::endl;
                        trafienie = false;
                        ktoTeraz = 0;
                    }


                }


                packet << ktoTeraz << trafienie << statusCode;
                SendGamePacket(packet, client);
                packet.clear();

                ktoTeraz = !ktoTeraz;

                packet << ktoTeraz << trafienie << X << Y << statusCode;
                SendGamePacket(packet, enemy);

                packet.clear();

                if(trafienie == true)
                {
                   round--;
                }

                trafienie = false;
                round++;

            }
        }
        //Pakiet zostal odebrany przetworzony i wyslany

    }
    std::cout << "KONCZE GRE, PRZYWRACAM KLIENTOW DO LOBBY! " << std::endl;


    clients.push_back(player1);
    clients.push_back(player2);
}
