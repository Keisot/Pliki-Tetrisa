#include <SFML/Graphics.hpp>
#include <iostream>
#include <cstdlib>
using namespace sf;

// Wymiary okna
const unsigned int WINDOW_WIDTH = 800;
const unsigned int WINDOW_HEIGHT = 800;

const int BOARD_WIDTH = 20;
const int BOARD_HEIGHT = 20;
const int BLOCK_SIZE = 40; // x pikseli na jeden kwadrat


// Tablica reprezentująca stan planszy (0 = puste, 1..7 = kolory klocków)
int board[BOARD_HEIGHT][BOARD_WIDTH] = { 0 };

// Kolory przypisane do poszczególnych klocków (0 to tło)
const Color COLORS[] = {
    Color(20, 20, 20),    // 0: Puste pole (bardzo ciemny szary/tło)
    Color::Cyan,          // 1: I
    Color::Blue,          // 2: J
    Color(255, 165, 0),   // 3: L (Pomarańczowy)
    Color::Yellow,        // 4: O
    Color::Green,         // 5: S
    Color(128, 0, 128),   // 6: T (Fioletowy)
    Color::Red            // 7: Z
};
struct Piece {
    int type; // 1..7
    int x, y; // Pozycja na siatce
    Vector2i shape[4]; // Względne współrzędne 4 kwadratów
};


void drawBoard(RenderWindow& window) {
    // 1. Stwarzamy pojedynczy szablon kwadratu
    RectangleShape block(Vector2f(BLOCK_SIZE, BLOCK_SIZE));

    // Opcjonalnie: cienka ramka, by widać było siatkę między klockami
    block.setOutlineThickness(-1.0f); // Ujemna wartość rysuje ramkę DO ŚRODKA kwadratu
    block.setOutlineColor(Color(40, 40, 40));

    // 2. Przechodzimy przez całą siatkę
    for (int y = 0; y < BOARD_HEIGHT; ++y) {
        for (int x = 0; x < BOARD_WIDTH; ++x) {
            int colorIndex = board[y][x];

            // Ustawiamy kolor bloku na podstawie wartości z tablicy
            block.setFillColor(COLORS[colorIndex]);

            // Przeliczamy współrzędne siatki (x, y) na piksele okna
            block.setPosition(Vector2f(x * BLOCK_SIZE, y * BLOCK_SIZE));

            // Rysujemy blok w oknie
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

    // 3 Kwadrat
    { { 0, 0 },{ 1, 0 },{ 0, -1 },{ 1, -1 } },
    // 4 falownik1
    { { -1, 0 },{ 0, 0 },{ 0, -1 },{ 1, -1 } }

};

Piece spawnPiece(RenderWindow& window,int shapeIndex) {
    RectangleShape kloc(Vector2f(BLOCK_SIZE, BLOCK_SIZE));
    Piece p;
    p.x = BOARD_WIDTH / 2;   // Start na środku szerokości planszy
    p.y = 1;                 // Start blisko górnej krawędzi (żeby klocki z y = -1 nie wystawały poza tablicę)

    for (int i = 0; i < 4; ++i) {
        p.shape[i] = SHAPES[shapeIndex][i];
        kloc.setFillColor(COLORS[shapeIndex+1]);
        kloc.setPosition(Vector2f((p.x + p.shape[i].x) * BLOCK_SIZE,(p.y + p.shape[i].y) * BLOCK_SIZE));
        window.draw(kloc);
    }
    return p;

}





int main() {
    // SFML 3: sf::VideoMode przyjmuje sf::Vector2u
    RenderWindow window(VideoMode({ WINDOW_WIDTH, WINDOW_HEIGHT }), "TETRIS - SFML 3 C++");
    window.setFramerateLimit(60);

    Clock clock;

    // --- Główna pętla gry ---

    while (window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();

        // 1. Obsługa zdarzeń (SFML 3 używa std::optional i window.pollEvent())
        while (const auto event = window.pollEvent()) {
            if (event->is<Event::Closed>()) {
                window.close();
            }
        }


        // 4. Renderowanie
        window.clear(Color::Black);
        drawBoard(window);
        spawnPiece(window, 4);
        window.display();
        
    }

    return 0;
}