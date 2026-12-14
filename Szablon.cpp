/*
#include <SFML/Graphics.hpp>
#include <iostream>

int main() {
    // 1. Inicjalizacja Okna
    const int windowWidth = 800;
    const int windowHeight = 600;
    sf::RenderWindow window(sf::VideoMode(windowWidth, windowHeight), "Pong w SFML");
    window.setFramerateLimit(60); // Blokada do 60 klatek na sekundę

    // 2. Paletki (Gracze)
    const sf::Vector2f paddleSize(20.f, 100.f);
    const float paddleSpeed = 8.f;

    // Lewy gracz
    sf::RectangleShape leftPaddle(paddleSize);
    leftPaddle.setFillColor(sf::Color::White);
    leftPaddle.setOrigin(paddleSize.x / 2.f, paddleSize.y / 2.f); // Środek obiektu jako punkt odniesienia
    leftPaddle.setPosition(50.f, windowHeight / 2.f);

    // Prawy gracz
    sf::RectangleShape rightPaddle(paddleSize);
    rightPaddle.setFillColor(sf::Color::White);
    rightPaddle.setOrigin(paddleSize.x / 2.f, paddleSize.y / 2.f);
    rightPaddle.setPosition(windowWidth - 50.f, windowHeight / 2.f);

    // 3. Piłka
    const float ballRadius = 10.f;
    sf::CircleShape ball(ballRadius);
    ball.setFillColor(sf::Color::Green);
    ball.setOrigin(ballRadius, ballRadius);
    ball.setPosition(windowWidth / 2.f, windowHeight / 2.f);

    // Prędkość i kierunek piłki
    sf::Vector2f ballVelocity(5.f, 5.f);

    // 4. Wynik i Napisy (Font & Text)
    sf::Font font;
    if (!font.loadFromFile("font.ttf")) {
        std::cerr << "Blad: Nie udalo sie wczytac czcionki 'font.ttf'! Upewnij sie, ze plik istnieje w folderze." << std::endl;
        // Można kontynuować grę bez tekstu, ale najlepiej przygotować plik czcionki
    }

    int leftScore = 0;
    int rightScore = 0;

    sf::Text scoreText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(40);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition(windowWidth / 2.f - 50.f, 20.f);

    // --- PĘTLA GŁÓWNA GRY ---
    while (window.isOpen()) {
        // --- KROK 1: OBSŁUGA ZDARZEŃ ---
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // --- KROK 2: AKTUALIZACJA LOGIKI GRY ---

        // Ruch Lewego Gracza (Klawisze W / S)
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) && leftPaddle.getPosition().y - paddleSize.y / 2.f > 0) {
            leftPaddle.move(0.f, -paddleSpeed);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S) && leftPaddle.getPosition().y + paddleSize.y / 2.f < windowHeight) {
            leftPaddle.move(0.f, paddleSpeed);
        }

        // Ruch Prawego Gracza (Strzałki Górna / Dolna)
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) && rightPaddle.getPosition().y - paddleSize.y / 2.f > 0) {
            rightPaddle.move(0.f, -paddleSpeed);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) && rightPaddle.getPosition().y + paddleSize.y / 2.f < windowHeight) {
            rightPaddle.move(0.f, paddleSpeed);
        }

        // Ruch piłki
        ball.move(ballVelocity);

        // Kolizje piłki ze ścianami (góra / dół)
        if (ball.getPosition().y - ballRadius < 0 || ball.getPosition().y + ballRadius > windowHeight) {
            ballVelocity.y = -ballVelocity.y; // Odbicie w osi Y
        }

        // Kolizje piłki z paletkami (AABB - uproszczona kolizja pudełkowa)
        if (ball.getGlobalBounds().intersects(leftPaddle.getGlobalBounds())) {
            // Odbicie i delikatne przyspieszenie piłki
            ballVelocity.x = -ballVelocity.x * 1.05f;
            ball.setPosition(leftPaddle.getPosition().x + paddleSize.x / 2.f + ballRadius, ball.getPosition().y); // Zapobiega utknięciu w paletce
        }
        if (ball.getGlobalBounds().intersects(rightPaddle.getGlobalBounds())) {
            ballVelocity.x = -ballVelocity.x * 1.05f;
            ball.setPosition(rightPaddle.getPosition().x - paddleSize.x / 2.f - ballRadius, ball.getPosition().y);
        }

        // Zdobywanie punktów (wypadnięcie piłki za lewą/prawą krawędź)
        if (ball.getPosition().x < 0) {
            rightScore++;
            // Reset piłki na środek i odwrócenie kierunku
            ball.setPosition(windowWidth / 2.f, windowHeight / 2.f);
            ballVelocity = sf::Vector2f(5.f, 5.f); // Reset prędkości
        }
        if (ball.getPosition().x > windowWidth) {
            leftScore++;
            ball.setPosition(windowWidth / 2.f, windowHeight / 2.f);
            ballVelocity = sf::Vector2f(-5.f, 5.f);
        }

        // Aktualizacja wyniku na ekranie
        scoreText.setString(std::to_string(leftScore) + "   :   " + std::to_string(rightScore));

        // --- KROK 3: RYSOWANIE OBIEKTÓW ---
        window.clear(sf::Color::Black); // Tło czarne

        // Rysowanie elementów na ekranie
        window.draw(leftPaddle);
        window.draw(rightPaddle);
        window.draw(ball);
        window.draw(scoreText);

        window.display(); // Wyrenderowanie i wyświetlenie gotowej klatki
    }

    return 0;
}

*/