#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include <cmath>
#include <cstdlib>

int main()
{
    // Create the main window
    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(800, 600)), "SFML window");

    // resim yükle
    sf::Texture KareDosya;
    if (!KareDosya.loadFromFile("kare.png")) {
        std::cerr << "Hata: kare.png dosyasi yuklenemedi!" << std::endl;
        return -1;
    }
    sf::Sprite KareResim(KareDosya);
    KareResim.setPosition(sf::Vector2f(300.f, 300.f));
    sf::Texture KirmiziDosya;
    if (!KirmiziDosya.loadFromFile("kirmizikare.png")) {
        std::cerr << "Hata: kirmizikare.png dosyasi yuklenemedi!" << std::endl;
        return -1;
    }
    sf::Sprite KirmiziResim(KirmiziDosya);
    KirmiziResim.setPosition(sf::Vector2f(220.f, 100.f));

    // Hareket hýzý
    float hareketHizi = 200.f; // piksel/saniye

    // Delta time için clock
    sf::Clock clock;

    // Start the game loop
    while (window.isOpen())
    {
        // Delta time hesapla
        float deltaTime = clock.restart().asSeconds();

        // Process events
        while (const std::optional event = window.pollEvent())
        {
            // Close window: exit
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        // Klavye kontrolü
        sf::Vector2f hareket(0.f, 0.f);

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
            hareket.x -= hareketHizi * deltaTime;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
            hareket.x += hareketHizi * deltaTime;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
            hareket.y -= hareketHizi * deltaTime;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
            hareket.y += hareketHizi * deltaTime;
        }

        // Pozisyonu güncelle
        KareResim.move(hareket);

        // Ekran sýnýrlarýný kontrol et (opsiyonel)
        sf::Vector2f pos = KareResim.getPosition();
        sf::FloatRect bounds = KareResim.getGlobalBounds();
        sf::FloatRect redBounds = KirmiziResim.getGlobalBounds();
        if (bounds.position.x < redBounds.position.x + redBounds.size.x &&
            bounds.position.x + bounds.size.x > redBounds.position.x &&
            bounds.position.y < redBounds.position.y + redBounds.size.y &&
            bounds.position.y + bounds.size.y > redBounds.position.y)
        {
            KareResim.setPosition(sf::Vector2f(200, 220));
        }
        if (pos.x < 0) KareResim.setPosition(sf::Vector2f(0, pos.y));
        if (pos.y < 0) KareResim.setPosition(sf::Vector2f(pos.x, 0));
        if (pos.x + bounds.size.x > 800) KareResim.setPosition(sf::Vector2f(800 - bounds.size.x, pos.y));
        if (pos.y + bounds.size.y > 600) KareResim.setPosition(sf::Vector2f(pos.x, 600 - bounds.size.y));

        // Clear screen
        window.clear();

        // Draw the sprite
        window.draw(KirmiziResim);
        window.draw(KareResim);

        // Update the window
        window.display();
    }

    return 0;
}