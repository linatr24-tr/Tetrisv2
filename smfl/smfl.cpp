#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <random>
#include <vector>
#include "ArkaP.h"
#include "Sekil.h"

std::random_device Sekil::rd;
std::mt19937 Sekil::gen(Sekil::rd());
sf::Clock Sekil::Saat;

int main()
{
    
    sf::Font font;
    if (!font.openFromFile("arial.ttf")) {
        std::cerr << "Font yüklenemedi\n";
        return -1;
    }
   
 


    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "SFML window");
    window.setFramerateLimit(60);
    
    ArkaP Dortgen;
    
    

    Sekil s1;
    s1.RastgeleSekilOlustur();
    s1.VertexOlustur();
    Dortgen.VertexOlustur();
    Dortgen.Hesapla();
    
    sf::Text text(font);
    std::string metin = "0";
    text.setFillColor(sf::Color::White);
    text.setPosition({ 450.f, 50.f });
    while (window.isOpen())
    {
        float graacd = s1.Grracd.restart().asSeconds();
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }
        
        // TÜM ENGELLERE KARŞI KONTROL
        std::vector<sf::FloatRect> tumEngeller = Dortgen.Engel;
       

        // Dolu blokları da ekle
        for (const auto& doluBlok : s1.Doluvec) {
            // Her dolu şeklin bloklarını ayrı ayrı ekle
            for (size_t i = 0; i < doluBlok.getVertexCount(); i += 6) {
                if (i + 5 < doluBlok.getVertexCount()) {
                    sf::Vector2f pos = doluBlok[i].position;
                    tumEngeller.push_back(sf::FloatRect({ pos.x, pos.y }, { s1.bloklukBoyut, s1.bloklukBoyut }));
                }
            }
        }
        s1.Reset();
        // GÜVENLİ hareket fonksiyonunu kullan
        
        s1.hareketGuvenlı(tumEngeller, s1.Doluvec, graacd);

        // Gravity - engelleri geç
        s1.gra(tumEngeller, graacd);
        s1.GameOver();
        metin = std::to_string(s1.SilinenS);
        text.setString(metin);
        
        window.clear();

        // Çizim
        if (!s1.Sekilvec.empty()) {
            window.draw(s1.Sekilvec.back());
        }

        for (const auto& s : s1.Doluvec) {
            window.draw(s);
        }

        for (const auto& s : Dortgen.Sekilvec) {
            window.draw(s);
        }
        window.draw(text);
        window.display();
    }
}