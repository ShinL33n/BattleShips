#include "Field.h"

Field::Field()
{
    //ctor
    //outline boxes
    for(int i=0;i<2;i++)
    {
        colorBox[i].setFillColor(sf::Color::Transparent);
        colorBox[i].setOutlineThickness(10);
        colorBox[i].setOutlineColor(sf::Color::Yellow);
        colorBox[i].setSize(sf::Vector2f(500,500));
        colorBox[i].setPosition(meshToCoords(sf::Vector2f((14*i)+10,5)));
    }


    for(int y = 0; y < 10; y++)
    {
        for(int x = 0; x < 10; x++)
        {
            playerField[x][y] = false;
        }
    }

    //Inits
    texturesLoad();
    textsLoad();
    playerMeshCreate();
    enemyMeshCreate();
    addShips();
    readyButton();
    countSegments();
}

Field::~Field()
{
    //dtor
    delete button;
    delete clicked;
    delete clickedShot;
    delete taken;

    for(int i = 0; i < 7;i++)
    {
        delete ship[i];
    }

    for(int i = 0; i < 10; i++)
    {
        for(int j = 0; j < 10; j++)
        {
            delete enemyMesh[i][j];
            delete playerMesh[i][j];
        }
    }

    //magiczny ukryty @.@
    delete playerMesh[9][10];

    std::cout << "Usuwanie zakonczone!" << std::endl;
}


sf::Vector2i Field::mesh(sf::RenderWindow* window)
{
    int width = window->getSize().x;
    int heigh = window->getSize().y;

    return sf::Vector2i(width/50, heigh/50);
}


//pozycja myszy do siatki np(540,230)->(10,4)
sf::Vector2f Field::mousePositionToMesh(sf::RenderWindow* window)
{
    int mousePosX = sf::Mouse::getPosition(*window).x;
    int mousePosY = sf::Mouse::getPosition(*window).y;

    return sf::Vector2f(mousePosX/50, mousePosY/50);
}


//koordynaty do siatki np(1,50)->(50,250)
sf::Vector2f Field::coordsToMesh(sf::Vector2f coords)
{
    return sf::Vector2f(coords.x/50, coords.y/50);
}


//siatka do koordynatów np(500,250)->(10,5)
sf::Vector2f Field::meshToCoords(sf::Vector2f coords)
{
    return sf::Vector2f(coords.x*50, coords.y*50);
}



void Field::playerMeshCreate()
{
    sf::Vector2f nextSeg(0,0);

    for(int i = 0;i<10;i++) {
        for(int j = 0;j<10;j++)
        {
            playerMesh[i][j] = new sf::Sprite;
            //playerMesh[i][j]->setScale(sf::Vector2f(50,50));
            playerMesh[i][j]->setTexture(this->df);
            playerMesh[i][j]->setPosition(meshToCoords(sf::Vector2f(10+nextSeg.x, 5+nextSeg.y)));

            nextSeg.x++;
        }

        nextSeg.y++;
        nextSeg.x=0;
    }
    //Empty rectangle
    playerMesh[0][10] = new sf::Sprite;
}


void Field::enemyMeshCreate()
{
    sf::Vector2f nextSeg(0,0);

    for(int i = 0;i<10;i++) {
        for(int j = 0;j<10;j++)
        {
            enemyMesh[i][j] = new sf::RectangleShape;
            enemyMesh[i][j]->setSize(sf::Vector2f(50,50));
            enemyMesh[i][j]->setFillColor(sf::Color(0,120,255));
            enemyMesh[i][j]->setOutlineColor(sf::Color(255,255,0));
            enemyMesh[i][j]->setOutlineThickness(1);
            enemyMesh[i][j]->setPosition(meshToCoords(sf::Vector2f(24+nextSeg.x, 5+nextSeg.y)));

            nextSeg.x++;
        }

        nextSeg.y++;
        nextSeg.x=0;
    }
}


bool Field::space(int coordsX, int coordsY)
{
    //printf("%i, %i :\n", coordsX, coordsY);


    int counter = 0;

    for(int i = 0; i < shipArrayNum; i++)
    {
        if(checkPlayerField[coordsX][coordsY] == i)
        {
            for(int x = coordsX-1; x < coordsX+2; x++){
                for(int y = coordsY-1; y < coordsY+2; y++)
                {
                    if(x >= 0 && y >=0 && x <=9 && y <= 9)
                    {
                        if(checkPlayerField[x][y] != i && checkPlayerField[x][y] != 9)
                            counter++;
                    }
                }
            }
        }
    }

    //printf("%i \n\n\n", counter);

    return (counter < 1);
}


void Field::setCheckPlayerField()
{
    for(int y = 0; y < 10; y++){
        for(int x = 0; x < 10; x++) {
            checkPlayerField[x][y] = 9;
        }
    }

    for(int x = 0; x < 10; x++) {
        for(int y = 0; y < 10; y++)
        {
            for(int i = 0; i < shipArrayNum; i++)
            {
                if(ship[i]->getPosition() == playerMesh[x][y]->getPosition())
                {
                    for(int j = 0; j < shipSize(i); j++)
                    {
                        if(!(this->isRotated[i]))
                            checkPlayerField[x+j][y] = i;

                        else
                            checkPlayerField[x][y+j] = i;
                    }
                }
            }
        }
    }
}


void Field::setPlayerShot(sf::RenderWindow *window)
{
    if(sf::Mouse::isButtonPressed(sf::Mouse::Left))
    {
        for(int x = 0; x < 10; x++) {
            for(int y = 0; y < 10; y++)
            {
                if(mousePositionToMesh(window) == coordsToMesh(sf::Vector2f(enemyMesh[x][y]->getPosition())))
                {
                    if(!(*clickedShot))
                    {
                        if(isPlayerReady(window))
                        {
                            playerShot.x = x;
                            playerShot.y = y;

                            printf("%i, %i\n", playerShot.x, playerShot.y);

                            *clickedShot = true;
                        }
                    }
                }
            }
        }
    }
    else
        *clickedShot = false;
}


bool Field::WasShooted(sf::Vector2i& shot)
{
    for(size_t it = 0; it < playerDoneShots.size(); it++)
    {
        if(playerDoneShots[it] == shot)
        {
            //std::cout << "Tutaj juz strzelales!" << std::endl;
            *clickedShot = false;
            return false;
        }
    }
    //std::cout << "Tutaj jeszcze nie strzelales!" << std::endl;
        return true;
}

void Field::shipCreator(int ID, sf::Vector2f coords)
{
    ship[ID] = new sf::RectangleShape;
    ship[ID]->setSize(sf::Vector2f(50*shipSize(ID), 50));
    ship[ID]->setTexture(shipTextures[ID]);
    ship[ID]->setPosition(coords);
}

int Field::shipSize(int shipID)
{
    int Size;

    if(shipID < 2)      Size = 2;
    else if(shipID < 4) Size = 3;
    else if(shipID < 6) Size = 4;
    else                Size = 5;

    return Size;
}

void Field::countSegments()
{
    for(int i = 0; i < this->shipArrayNum; i++)
    {
        this->segmentsCount += shipSize(i);
    }
}

void Field::addShips()
{
    shipCreator(0, sf::Vector2f(meshToCoords(sf::Vector2f(10,5))));
    shipCreator(1, sf::Vector2f(meshToCoords(sf::Vector2f(10,7))));
    shipCreator(2, sf::Vector2f(meshToCoords(sf::Vector2f(10,9))));
    shipCreator(3, sf::Vector2f(meshToCoords(sf::Vector2f(10,11))));
    shipCreator(4, sf::Vector2f(meshToCoords(sf::Vector2f(10,13))));
    shipCreator(5, sf::Vector2f(meshToCoords(sf::Vector2f(14,5))));
    shipCreator(6, sf::Vector2f(meshToCoords(sf::Vector2f(14,7))));


    /*shipCreator(0, sf::Vector2f(meshToCoords(sf::Vector2f(1,3))));
    shipCreator(1, sf::Vector2f(meshToCoords(sf::Vector2f(1,5))));
    shipCreator(2, sf::Vector2f(meshToCoords(sf::Vector2f(1,7))));
    shipCreator(3, sf::Vector2f(meshToCoords(sf::Vector2f(1,9))));
    shipCreator(4, sf::Vector2f(meshToCoords(sf::Vector2f(1,11))));
    shipCreator(5, sf::Vector2f(meshToCoords(sf::Vector2f(1,13))));
    shipCreator(6, sf::Vector2f(meshToCoords(sf::Vector2f(1,15))));*/
}


void Field::shipPosition(sf::RenderWindow *window)
{
    if(sf::Mouse::isButtonPressed(sf::Mouse::Left))
    {
        for(int i = 0; i < this->shipArrayNum; i++)
        {
            for(int j = 0; j < shipSize(i); j++)
            {
                if(!(this->isRotated[i]))
                {
                    if(mousePositionToMesh(window).x == coordsToMesh(ship[i]->getPosition()).x && mousePositionToMesh(window).y == coordsToMesh(ship[i]->getPosition()).y + j)
                    {
                        *taken = true;

                        while(*taken)
                        {
                            ship[i]->setPosition(meshToCoords(mousePositionToMesh(window)));

                            scrolled(window, i);
                            draw(window);


                            if(!(sf::Mouse::isButtonPressed(sf::Mouse::Left)))
                                       *taken = false;
                        }
                    }
                }

                else
                {
                    if(mousePositionToMesh(window).x == coordsToMesh(ship[i]->getPosition()).x + j && mousePositionToMesh(window).y == coordsToMesh(ship[i]->getPosition()).y)
                    {
                        *taken = true;

                        while(*taken)
                        {
                            ship[i]->setPosition(meshToCoords(mousePositionToMesh(window)));

                            scrolled(window, i);
                            draw(window);


                            if(!(sf::Mouse::isButtonPressed(sf::Mouse::Left)))
                                       *taken = false;
                        }
                    }
                }
            }
        }
    }
}


void Field::scrolled(sf::RenderWindow *window, int shipID)
{
    sf::Event event;

        while (window->pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window->close();


            if (event.type == sf::Event::MouseWheelScrolled)
            {
                if(*taken)
                {

                    if (event.mouseWheelScroll.delta > 0)
                    {
                        this->scrollTime++;

                        if (this->scrollTime >= 2)
                        {
                            this->isRotated[shipID] = true;
                            this->scrollTime = 0;
                            ship[shipID] = new sf::RectangleShape;
                            ship[shipID]->setPosition(meshToCoords(mousePositionToMesh(window)));
                            ship[shipID]->setSize(sf::Vector2f(50*shipSize(shipID),50));
                            ship[shipID]->setTexture(shipTextures[shipID]);
                        }
                    }

                    else
                    {
                        this->scrollTime--;

                        if (this->scrollTime <= -2)
                        {
                            this->isRotated[shipID] = false;
                            this->scrollTime = 0;
                            ship[shipID] = new sf::RectangleShape;
                            ship[shipID]->setPosition(meshToCoords(mousePositionToMesh(window)));
                            ship[shipID]->setSize(sf::Vector2f(50,50*shipSize(shipID)));
                            ship[shipID]->setTexture(shipTextures[shipID+7]);
                        }
                    }
                }
            }
        }
}


void Field::readyButton()
{
    button = new sf::RectangleShape;
    button->setSize(sf::Vector2f(100,50));
    button->setFillColor(sf::Color(0,0,0,0));
    button->setPosition(meshToCoords(sf::Vector2f(18,17)));
}


void Field::buttonPress(sf::RenderWindow *window)
{
    if(sf::Mouse::isButtonPressed(sf::Mouse::Left))
    {
        if((mousePositionToMesh(window).x == coordsToMesh(button->getPosition()).x || mousePositionToMesh(window).x == coordsToMesh(button->getPosition()).x + 1) && mousePositionToMesh(window).y == coordsToMesh(button->getPosition()).y)
        {
            if(!(*clicked))
            {
                fieldDone(window);
                *clicked = true;
            }
        }
    }
    else
        *clicked = false;
}


bool Field::isPlayerReady(sf::RenderWindow *window)
{
    setCheckPlayerField();

    //debug();

    int segmentsInField = 0;
    bool areSpacesBetween = true;

    for(int x = 0; x < 10; x++){
        for(int y = 0; y < 10; y++)
        {
            if(!(space(x,y)))
                areSpacesBetween = false;

            for(int i = 0; i < shipArrayNum; i++){
                if(checkPlayerField[x][y] == i)
                    segmentsInField++;
            }
        }
    }

    return (segmentsInField == segmentsCount && areSpacesBetween);
}


bool Field::setPlayerField(sf::RenderWindow *window)
{
    if(isPlayerReady(window))
    {
        for(int x = 0; x < 10; x++){
            for(int y = 0 ;y < 10; y++)
            {
                for(int i = 0; i < shipArrayNum; i++)
                {
                    if(checkPlayerField[x][y] == i)
                        playerField[x][y] = true;
                }
            }
        }
        return true;
    }
    else
        return false;
}

void Field::updateInput(sf::RenderWindow* window)
{
    scrolled(window, 0);
    shipPosition(window);
    buttonPress(window);
}


void Field::draw(sf::RenderWindow* window)
{
    window->clear();
    window->draw(this->backgoundSprite);

    window->draw(this->text[this->textCode]);

    window->draw(*button);



    //rysuje statki na domyœlnej pozycji
    for(int i = 0; i < this->shipArrayNum; i++)
    {
        window->draw(*ship[i]);
    }

    //rysuje siatke dla gracza i przeciwnika
    for(int i = 0; i < 10; i++)
    {
        for(int j = 0; j < 10; j++)
        {
            window->draw(*playerMesh[i][j]);
            window->draw(*enemyMesh[i][j]);
        }
    }

    window->draw(colorBox[0]);
    window->draw(colorBox[1]);

    window->display();
}


void Field::fieldDone(sf::RenderWindow *window)
{
    if(setPlayerField(window)) //wysyla tablice playerField[][] -> tablica bool statki/woda do serwera && wysyła playerShot -> coordynaty strzalu w pole przeciwnika
    {
        debug0();
        printf("wszsytko ok \n");//debug();
        colorBox[0].setOutlineColor(sf::Color(45, 215, 15));
        playerIsReady = true;
        boardSet = true;
        this->textCode = 2;
    }

    else //kaze graczowi ustawic statki w dobrej pozycji
        {
            printf("ustaw statki dobrze \n");
            playerIsReady = false;
            boardSet = false;
            this->textCode = 1;
        }//debug();}

}


void Field::texturesLoad()
{
    this->boardBg.loadFromFile("Graphics/plansza.png");

    this->backgoundSprite.setTexture(this->boardBg);

    boom.loadFromFile("Graphics/boom.png");
    miss.loadFromFile("Graphics/miss.png");
    df.loadFromFile("Graphics/default.png");

    for(int i = 0; i < 14; i++)
        shipTextures[i] = new sf::Texture;

    shipTextures[0]->loadFromFile("Graphics/ships/2v1pR.png");
    shipTextures[1]->loadFromFile("Graphics/ships/2v2pR.png");
    shipTextures[2]->loadFromFile("Graphics/ships/3v1pR.png");
    shipTextures[3]->loadFromFile("Graphics/ships/3v2pR.png");
    shipTextures[4]->loadFromFile("Graphics/ships/4v1pR.png");
    shipTextures[5]->loadFromFile("Graphics/ships/4v2pR.png");
    shipTextures[6]->loadFromFile("Graphics/ships/5pR.png");
    shipTextures[7]->loadFromFile("Graphics/ships/2v1pN.png");
    shipTextures[8]->loadFromFile("Graphics/ships/2v2pN.png");
    shipTextures[9]->loadFromFile("Graphics/ships/3v1pN.png");
    shipTextures[10]->loadFromFile("Graphics/ships/3v2pN.png");
    shipTextures[11]->loadFromFile("Graphics/ships/4v1pN.png");
    shipTextures[12]->loadFromFile("Graphics/ships/4v2pN.png");
    shipTextures[13]->loadFromFile("Graphics/ships/5pN.png");
}


void Field::textsLoad()
{
    this->LatoRegular.loadFromFile("Lato-Regular.ttf");

    for(int i = 0; i < 6; i++)
    {
        this->text[i].setFont(LatoRegular);
        this->text[i].setPosition(sf::Vector2f(1205,859));
        this->text[i].setCharacterSize(25);
    }

    this->text[0].setString("");
    this->text[1].setString("UMIESC STATKI W POPRAWNEJ POZYCJI!");
    this->text[2].setString("WSZYSTKO OK.  SZUKAM GRY...");
    this->text[3].setString("TWOJA KOLEJ!");
    this->text[4].setString("KOLEJ PRZECIWNIKA!");
    this->text[5].setString("RESETUJE PLANSZE...");
}


void Field::debug0()
{
    printf("\n");

    for(int xd = 0;xd<10;xd++)
    {
        for(int xdd=0;xdd<10;xdd++)
        {
            printf("%d ", playerField[xd][xdd]);
        }

        printf("\n");
    }
    printf("\n");
}

void Field::debug()
{
    printf("\n");

    for(int xd = 0;xd<10;xd++)
    {
        for(int xdd=0;xdd<10;xdd++)
        {
            printf("%d ", checkPlayerField[xd][xdd]);
        }

        printf("\n");
    }
    printf("\n");
}

void Field::reset()
{
    for(int y = 0; y < 10; y++)
    {
        for(int x = 0; x < 10; x++)
        {
            playerField[x][y] = false;
        }
    }

    for(int i = 0; i < 7;i++)
    {
        delete ship[i];
        isRotated[i] = 1;
    }

    for(int i = 0; i < 10; i++)
    {
        for(int j = 0; j < 10; j++)
        {
            delete enemyMesh[i][j];
            delete playerMesh[i][j];
        }
    }

    for(int y = 0; y < 10; y++){
        for(int x = 0; x < 10; x++) {
            checkPlayerField[x][y] = 9;
        }
    }

    colorBox[0].setOutlineColor(sf::Color::Yellow);
    colorBox[1].setOutlineColor(sf::Color::Yellow);

    playerIsReady = 0;
    boardSet = 0;
    playerDoneShots.clear();

    playerMeshCreate();
    enemyMeshCreate();
    addShips();
}
