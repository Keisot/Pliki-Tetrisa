#include <SFML/Graphics.hpp>
#include <iostream>
#include <cstdlib>
#include <random>
#include <SFML/Audio.hpp>
using namespace sf;
using namespace std;

const unsigned int WINDOW_WIDTH = 480;
const unsigned int WINDOW_HEIGHT = 880;

const int BOARD_WIDTH = 12;
const int BOARD_HEIGHT = 22;
const int BLOCK_SIZE = 40;
int plansza[BOARD_WIDTH][BOARD_HEIGHT];
Vector2f grawitacja(0.f, 40.f);
Vector2f prawo(40.f, 0.f);
Vector2f obrot(0.f, 0.f);


const Color COLORS[] = {
    Color(20, 20, 20),    // 0: 
    Color::Cyan,          // 1: I
    Color::Blue,          // 2: J
    Color(255, 165, 0),   // 3: L 
    Color::Yellow,        // 4: O
    Color::Green,         // 5: Z
    Color(128, 0, 128),   // 6: T 
    Color::Red,            // 7: S
    Color(0,0,0)       // 8 :NULL
};
struct Piece {
    int type;
    int x, y;
    Vector2i shape[4];
};


void drawBoard(RenderWindow& window)
{
    RectangleShape block(Vector2f(BLOCK_SIZE, BLOCK_SIZE));

    block.setOutlineThickness(-1.0f);
    block.setOutlineColor(Color(40, 40, 40));

    for (int y = 0; y < BOARD_HEIGHT; y++)
    {
        for (int x = 0; x < BOARD_WIDTH; x++)
        {
            int colorIndex = plansza[x][y];


            block.setFillColor(COLORS[colorIndex]);


            block.setPosition(Vector2f(x * BLOCK_SIZE, y * BLOCK_SIZE));

            window.draw(block);


        }
    }
}










const Vector2i SHAPES[7][4] = {
    // 0 (type 1): I - prosta linia
    { { -1, 0 },{ 0, 0 },{ 1, 0 },{ 2, 0 } },

    // 1 (type 2): J
    { { -1, -1 },{ -1, 0 },{ 0, 0 },{ 1, 0 } },

    // 2 (type 3): L
    { { -1, 0 },{ 0, 0 },{ 1, 0 },{ 1, -1 } },

    // 3 Kwadrat O
    { { 0, 0 },{ 1, 0 },{ 0, -1 },{ 1, -1 } },
    // 4 falownik1 Z
    { { -1, 0 },{ 0, 0 },{ 0, 1 },{ 1, 1 } },
    // 5 T
    { { -1, 0 },{ 0, 0 },{ 1, 0 },{ 0, -1 } },
    // 6 S
    { { -1, 0 },{ 0, 0 },{ 0, -1 },{ 1, -1 } },

};

vector klocki(4, RectangleShape(Vector2f(BLOCK_SIZE, BLOCK_SIZE)));


Piece spawnPiece(RenderWindow& window, int shapeIndex) {
    RectangleShape kloc(Vector2f(BLOCK_SIZE, BLOCK_SIZE));
    Piece p;
    p.x = BOARD_WIDTH / 2;
    p.y = 2;

    for (int i = 0; i < 4; ++i) {
        p.shape[i] = SHAPES[shapeIndex][i];
        kloc.setFillColor(COLORS[shapeIndex + 1]);
        kloc.setPosition(Vector2f((p.x + p.shape[i].x) * BLOCK_SIZE, (p.y + p.shape[i].y) * BLOCK_SIZE));
        window.draw(kloc);
        klocki[i] = kloc;

    }
    return p;

}




Clock zegar;
Clock spadek;
Clock zegarKlawiatury;
int randomNum = 0;
int ruch = 1;

int main()
{
    Music soundtrack;
    soundtrack.openFromFile("Tetris99-MainTheme.mp3");
    soundtrack.setLooping(true);
    soundtrack.setVolume(45.f);
    soundtrack.play();
    RenderWindow window(VideoMode({ WINDOW_WIDTH, WINDOW_HEIGHT }), "TETRIS - SFML 3 C++");
    window.setFramerateLimit(60);
    srand(time(0));
    randomNum = rand() % 7;
    randomNum = 0;
    spawnPiece(window, randomNum);
    for (int y = 0; y < BOARD_HEIGHT; y++)
    {
        for (int x = 0; x < BOARD_WIDTH; x++)
        {
            if (y < BOARD_HEIGHT)
            {
                plansza[x][y] = 0;
            }
            if (x == 0)
            {
                plansza[x][y] = 8;
            }
            if (x == (BOARD_WIDTH-1))
            {
                plansza[x][y] = 8;
            }

            if (y == 0)
            {
                plansza[x][y] = 8;
            }
            if (y == (BOARD_HEIGHT-1))
            {
                plansza[x][y] = 8;
            }
        }

    }




    while (window.isOpen()) {
        float deltaTime = zegar.restart().asSeconds();

        while (const auto event = window.pollEvent())
        {
            if (event->is<Event::Closed>())
            {
                window.close();
            }
        }
        drawBoard(window);



        if (spadek.getElapsedTime().asSeconds() >= 0.80f)
        {

            for (int i = 0; i < 4; i++)
            {
                klocki[i].move(grawitacja);
            }
            spadek.restart();
            for (int i = 0; i < 4; i++)
            {

                Vector2f koordynaty = klocki[i].getPosition();
                int wysokosc = koordynaty.y / BLOCK_SIZE;
                int szerokosc = koordynaty.x / BLOCK_SIZE;
                if (plansza[szerokosc][wysokosc] > 0)
                {
                    for (int i = 0; i < 4; i++)
                    {
                        klocki[i].move(-grawitacja);
                        Vector2f koordynaty = klocki[i].getPosition();
                        int wysokosc = koordynaty.y / BLOCK_SIZE;
                        int szerokosc = koordynaty.x / BLOCK_SIZE;
                        plansza[szerokosc][wysokosc] = randomNum + 1;

                    }
                    srand(time(0));
                    randomNum = rand() % 7;
                    spawnPiece(window, randomNum);
                    ruch = 1;
                    break;
                }
            }

        }

        if (zegarKlawiatury.getElapsedTime().asSeconds() >= 0.08f)
        {
            zegarKlawiatury.restart();
            if (Keyboard::isKeyPressed(Keyboard::Key::D))
            {

                for (int i = 0; i < 4; i++)
                {
                    klocki[i].move(prawo);
                }



                for (int i = 3; i >= 0; i--)
                {
                    Vector2f koordynaty = klocki[i].getPosition();
                    int wysokosc = koordynaty.y / BLOCK_SIZE;
                    int szerokosc = koordynaty.x / BLOCK_SIZE;

                    if (plansza[szerokosc][wysokosc] > 0 or szerokosc == 20)
                    {
                        for (int j = 0; j < 4; j++)
                        {
                            klocki[j].move(-prawo);
                        }

                    }
                }
                for (int i = 0; i < 4; i++)
                {
                    window.draw(klocki[i]);
                }

            }
            if (Keyboard::isKeyPressed(Keyboard::Key::A))
            {

                for (int i = 0; i < 4; i++)
                {
                    klocki[i].move(-prawo);
                }


                for (int i = 0; i < 4; i++)
                {

                    Vector2f koordynaty = klocki[i].getPosition();
                    int wysokosc = koordynaty.y / BLOCK_SIZE;
                    int szerokosc = koordynaty.x / BLOCK_SIZE;

                    if (plansza[szerokosc][wysokosc] > 0 or szerokosc == -1)
                    {
                        for (int j = 0; j < 4; j++)
                        {
                            klocki[j].move(prawo);
                        }
                        break;
                    }
                }
                for (int i = 0; i < 4; i++)
                {
                    window.draw(klocki[i]);
                }

            }
            if (Keyboard::isKeyPressed(Keyboard::Key::W))
            {
                if (randomNum == 0)
                {
                    //Dla każdej pozycji inny ruch jest ruchem obrotowym, sa 4 rodzaje polozenia
                    if (ruch == 5)
                    {
                        ruch = 1;
                    }

                    // 1 : polozenie bazowe [(-1,-1),0,(1,1),(2,2)]                
                    if (ruch == 1)
                    {
                        for (int i = 0; i < 4; i++)
                        {
                            if (i == 0)
                            {
                                Vector2f obrot(80.f, 40.f);
                                klocki[i].move(obrot);
                                
                            }
                            else if (i == 1)
                            {
                                Vector2f obrot(40.f, 0.f);
                                klocki[i].move(obrot);
                            }
                            else if (i == 2)
                            {
                                Vector2f obrot(0.f, -40.f);
                                klocki[i].move(obrot);
                            }
                            else if (i == 3)
                            {
                                Vector2f obrot(-40.f, -80.f);
                                klocki[i].move(obrot);
                                for (int j = 0; j < 4; j++)
                                {
                                    Vector2f koordynaty = klocki[j].getPosition();
                                    int wysokosc = koordynaty.y / BLOCK_SIZE;
                                    int szerokosc = koordynaty.x / BLOCK_SIZE;
                                    if (plansza[szerokosc][wysokosc] > 0)
                                    {
                                        for (int k = 0; k < 4; k++)
                                        {
                                            if (k == 0)
                                            {
                                                Vector2f obrot(80.f, 40.f);
                                                klocki[k].move(-obrot);

                                            }
                                            else if (k == 1)
                                            {
                                                Vector2f obrot(40.f, 0.f);
                                                klocki[k].move(-obrot);
                                            }
                                            else if (k == 2)
                                            {
                                                Vector2f obrot(0.f, -40.f);
                                                klocki[k].move(-obrot);
                                            }
                                            else if (k == 3)
                                            {
                                                Vector2f obrot(-40.f, -80.f);
                                                klocki[i].move(-obrot);
                                            }
                                        }
                                        ruch--;
                                        break;
                                    }
                                }
                            }
                        }
                        ruch++;
                    }
                    // 2 - po jednym W [(2,1),(1,0),(0,-1),(-1,-2)]
                    else if (ruch == 2)
                    {
                        for (int i = 0; i < 4; i++)
                        {
                            if (i == 0)
                            {
                                Vector2f obrot(-80.f, -40.f);
                                klocki[i].move(obrot);
                            }
                            else if (i == 1)
                            {
                                Vector2f obrot(-40.f, 0.f);
                                klocki[i].move(obrot);
                            }
                            else if (i == 2)
                            {
                                Vector2f obrot(0.f, 40.f);
                                klocki[i].move(obrot);
                            }
                            else if (i == 3)
                            {
                                Vector2f obrot(40.f, 80.f);
                                klocki[i].move(obrot);
                                for (int j = 0; j < 4; j++)
                                {
                                    Vector2f koordynaty = klocki[j].getPosition();
                                    int wysokosc = koordynaty.y / BLOCK_SIZE;
                                    int szerokosc = koordynaty.x / BLOCK_SIZE;
                                    if (plansza[szerokosc][wysokosc] > 0)
                                    {
                                        for (int k = 0; k < 4; k++)
                                        {
                                            if (k == 0)
                                            {
                                                Vector2f obrot(-80.f, -40.f);
                                                klocki[k].move(-obrot);

                                            }
                                            else if (k == 1)
                                            {
                                                Vector2f obrot(-40.f, 0.f);
                                                klocki[k].move(-obrot);
                                            }
                                            else if (k == 2)
                                            {
                                                Vector2f obrot(0.f, 40.f);
                                                klocki[k].move(-obrot);
                                            }
                                            else if (k == 3)
                                            {
                                                Vector2f obrot(40.f, 80.f);
                                                klocki[i].move(-obrot);
                                            }
                                        }
                                        ruch--;
                                        break;
                                    }
                                }
                            }
                        }
                        ruch++;
                    }
                    
                    //Pozycja 3-cia [(-2,-1),(-1,0),(0,1),(1,2)]
                    else if (ruch == 3)
                    {
                        for (int i = 0; i < 4; i++)
                        {
                            if (i == 0)
                            {
                                Vector2f obrot(40.f, 40.f);
                                klocki[i].move(obrot);
                            }
                            else if (i == 1)
                            {
                                Vector2f obrot(0.f, 0.f);
                                klocki[i].move(obrot);
                            }
                            else if (i == 2)
                            {
                                Vector2f obrot(-40.f, -40.f);
                                klocki[i].move(obrot);
                            }
                            else if (i == 3)
                            {
                                Vector2f obrot(-80.f, -80.f);
                                klocki[i].move(obrot);
                                for (int j = 0; j < 4; j++)
                                {
                                    Vector2f koordynaty = klocki[j].getPosition();
                                    int wysokosc = koordynaty.y / BLOCK_SIZE;
                                    int szerokosc = koordynaty.x / BLOCK_SIZE;
                                    if (plansza[szerokosc][wysokosc] > 0)
                                    {
                                        for (int k = 0; k < 4; k++)
                                        {
                                            if (k == 0)
                                            {
                                                Vector2f obrot(40.f, 40.f);
                                                klocki[k].move(-obrot);

                                            }
                                            else if (k == 1)
                                            {
                                                Vector2f obrot(0.f, 0.f);
                                                klocki[k].move(-obrot);
                                            }
                                            else if (k == 2)
                                            {
                                                Vector2f obrot(-40.f, -40.f);
                                                klocki[k].move(-obrot);
                                            }
                                            else if (k == 3)
                                            {
                                                Vector2f obrot(-80.f, -80.f);
                                                klocki[i].move(-obrot);
                                            }
                                        }
                                        ruch--;
                                        break;
                                    }
                                }

                            }
                        }
                        ruch++;
                    }
                    //Pozycja 4-ta [(1,1),0,(-1,-1),(-2,-2)]
                    else if (ruch == 4)
                    {
                         for (int i = 0; i < 4; i++)
                         {
                            if (i == 0)
                            {
                                Vector2f obrot(-40.f, -40.f);
                                klocki[i].move(obrot);
                            }
                            else if (i == 1)
                            {
                                Vector2f obrot(0.f, 0.f);
                                klocki[i].move(obrot);
                            }
                            else if (i == 2)
                            {
                                Vector2f obrot(40.f, 40.f);
                                klocki[i].move(obrot);
                            }
                            else if (i == 3)
                            {
                                Vector2f obrot(80.f, 80.f);
                                klocki[i].move(obrot);
                                for (int j = 0; j < 4; j++)
                                {
                                    Vector2f koordynaty = klocki[j].getPosition();
                                    int wysokosc = koordynaty.y / BLOCK_SIZE;
                                    int szerokosc = koordynaty.x / BLOCK_SIZE;
                                    if (plansza[szerokosc][wysokosc] > 0)
                                    {
                                        for (int k = 0; k < 4; k++)
                                        {
                                            if (k == 0)
                                            {
                                                Vector2f obrot(-40.f, -40.f);
                                                klocki[k].move(-obrot);

                                            }
                                            else if (k == 1)
                                            {
                                                Vector2f obrot(0.f, 0.f);
                                                klocki[k].move(-obrot);
                                            }
                                            else if (k == 2)
                                            {
                                                Vector2f obrot(40.f, 40.f);
                                                klocki[k].move(-obrot);
                                            }
                                            else if (k == 3)
                                            {
                                                Vector2f obrot(80.f, 80.f);
                                                klocki[i].move(-obrot);
                                            }
                                        }
                                        ruch--;
                                        break;
                                    }
                                }
                            }
                         }
                         ruch++;
                    }
                }
            }

            if (Keyboard::isKeyPressed(Keyboard::Key::S))
            {

                for (int i = 0; i < 4; i++)
                {
                    klocki[i].move(grawitacja);
                }


                for (int i = 0; i < 4; i++)
                {

                    Vector2f koordynaty = klocki[i].getPosition();
                    int wysokosc = koordynaty.y / BLOCK_SIZE;
                    int szerokosc = koordynaty.x / BLOCK_SIZE;
                    if (plansza[szerokosc][wysokosc] > 0)
                    {
                        for (int i = 0; i < 4; i++)
                        {
                            klocki[i].move(-grawitacja);
                            Vector2f koordynaty = klocki[i].getPosition();
                            int wysokosc = koordynaty.y / BLOCK_SIZE;
                            int szerokosc = koordynaty.x / BLOCK_SIZE;
                            plansza[szerokosc][wysokosc] = randomNum + 1;

                        }

                        srand(time(0));
                        randomNum = rand() % 7;
                        spawnPiece(window, randomNum);
                        ruch = 1;
                        break;
                    }
                }
                for (int i = 0; i < 4; i++)
                {
                    window.draw(klocki[i]);
                    
                }
            }
        }




        for (int i = 0; i < 4; i++)
        {
            window.draw(klocki[i]);
        }

        window.display();

    }

    return 0;
}