#ifndef SERVERNETWORK_H
#define SERVERNETWORK_H

#include <SFML/Network.hpp>
#include <vector>
#include <iostream>
#include <thread>
#include <chrono>

class ServerNetwork
{
private:
    unsigned short port;
    sf::TcpListener listener;
    sf::SocketSelector selector;
    std::vector<sf::TcpSocket*> clients;

    //For handling multiple games
    std::vector<std::thread> threads;

    //finding 2 players to start game
    sf::TcpSocket* players[2];
    unsigned int licznik_graczy;

public:
    //Network
    ServerNetwork();
    void Run();
    void ManageNewConnections();
    void DisconnectClient(sf::TcpSocket*, size_t);
    void ManagePackets();
    void ReceivePacket(sf::TcpSocket*, size_t);
    void BroadcastPacket(sf::Packet& ,sf::IpAddress, unsigned short);
    //Ingame communication
    void SendGamePacket(sf::Packet&, sf::TcpSocket*);
    //Game
    void RunGame(sf::TcpSocket*, sf::TcpSocket*);

};

#endif // SERVERNETWORK_H
