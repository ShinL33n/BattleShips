#ifndef CLIENTNETWORK_H
#define CLIENTNETWORK_H

#include <SFML/Network.hpp>
#include "Field.h"

#include <iostream>
#include <thread>
#include <chrono>

class ClientNetwork
{
	bool isConnected = false;
	sf::Packet last_packet;
	sf::Packet packet;

public:
	ClientNetwork();
    sf::TcpSocket socket;

    //Zmienne dla petli gry
	bool ktoTeraz = 0;
    bool trafienie = 0;
    short statusCode = 0;
    //Do strzalu
    int X=0; int Y=10;
    //Prosba o dolaczenie do gry
    bool lobbyCode = 1;
    bool GameIsReady = 0;
    bool restartGame = 0;


	void Connect(const char *, unsigned short);
	void ReceivePackets(sf::TcpSocket *);
	void SendPacket(sf::Packet &);
    void IniBoardToServer(Field*);
    void updatePlayerShot(Field*, sf::RenderWindow*);
    void updatePlayerMesh(Field*);
    bool Endgame();
	void Run();
};

#endif // CLIENTNETWORK_H
