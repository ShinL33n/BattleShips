#ifndef FIELD_H
#define FIELD_H

#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>

class Field
{
    //Publiczne Metody
    public:
        Field();
        ~Field();

        //Accessors
        bool WasShooted(sf::Vector2i&);

        //Update
        void updateInput(sf::RenderWindow* window);
        void setPlayerShot(sf::RenderWindow *window);
        void reset();
        //Draw
        void draw(sf::RenderWindow* window);

        //Debug
        void debug();
        void debug0();

    //Publiczne Zmienne
    public:
        //shapes
        sf::RectangleShape colorBox[2];
        sf::Sprite* playerMesh[10][11];
        sf::RectangleShape* enemyMesh[10][10];

        //shots
        std::vector<sf::Vector2i> playerDoneShots;
        sf::Vector2i playerShot;

        //booleans
        bool playerIsReady = false;
        bool playerField[10][10];
        bool* clickedShot = new bool(false);

        //texts
        int textCode = 0;

        //
        sf::Texture boom;
        sf::Texture miss;
        sf::Texture df;

    // Prywatne metody
    private:

        //Mesh
        sf::Vector2i mesh(sf::RenderWindow* window);
        sf::Vector2f mousePositionToMesh(sf::RenderWindow* window);
        sf::Vector2f meshToCoords(sf::Vector2f coords);
        sf::Vector2f coordsToMesh(sf::Vector2f coords);

        void playerMeshCreate();
        void enemyMeshCreate();

        //Ships
        void shipCreator(int ID, sf::Vector2f coords);
        void addShips();
        void readyButton();
        void countSegments();
        void shipPosition(sf::RenderWindow *window);

        int shipSize(int shipID);

        //Update
        void scrolled(sf::RenderWindow *window, int shipID);

        //Accessors
        void setCheckPlayerField();
        bool setPlayerField(sf::RenderWindow *window);
        bool space(int coordsX, int coordsY);
        bool isPlayerReady(sf::RenderWindow *window);
        void buttonPress(sf::RenderWindow *window);
        void fieldDone(sf::RenderWindow *window);

        //Textures and fonts
        void texturesLoad();
        void textsLoad();

    // Prywatne zmienne
    private:
        //Shapes
        sf::RectangleShape* ship[7];
        sf::RectangleShape* button;

        //booleans
        bool* taken = new bool(false);
        bool* clicked = new bool(false);
        bool boardSet = false;
        bool isRotated[7] = {1,1,1,1,1,1,1};

        //Ships
        // 0-9
        int checkPlayerField[10][10];

        int scrollTime = 0;
        int shipArrayNum = sizeof(ship)/sizeof(ship[0]);
        int segmentsCount = 0;

        //Textures, sprites
        sf::Texture boardBg;
        sf::Sprite backgoundSprite;
        sf::Texture* shipTextures[14];
        //2v1pN, 2v1pR, 2v2pN, 2v2pR, 3v1pN, 3v1pR, 3v2pN, 3v2pR, 4v1pN, 4v1pR, 4v2pN, 4v2pR, 5pN, 5pR;

        //Fonts, texts
        sf::Font LatoRegular;
        sf::Text text[6];

};

#endif // FIELD_H
