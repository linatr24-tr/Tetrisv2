#pragma once
#include <iostream>
#include <random>
#include <SFML/Graphics.hpp>

class Sekil
{
private:
    static std::random_device rd;
    static std::mt19937 gen;
    static sf::Clock Saat;
    sf::Clock TusSaat;

   

public:
    float dusmeTimer = 0.0f;
    float dusmeHizi = 0.45f; // 0.45 saniyede bir 17 piksel
    sf::VertexArray Tile;
    float bloklukBoyut = 16.f;
    std::vector<std::vector <int>> matris;
    sf::Color Renk;
    float x = 216;
    float y = 100;
    std::vector<sf::VertexArray> Sekilvec;
    std::vector<sf::VertexArray> Doluvec;
    std::vector<std::vector<int>> Dolu;
    sf::Clock Gracd;
    bool Tus = false;
    bool Yerdemi = false;
    float cd = 0.2f;
    int SilinenS=0;
    sf::Clock Grracd;
    float yatayTimer = 0.0f;
    float yatayCd = 0.15f;

    Sekil() : Tile(sf::PrimitiveType::Triangles)
    {
        Dolu =  {
                {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},//0
                {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},//1
                {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},//2
                {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},//3
                {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},//4
                {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},//5
                {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},//6
                {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},//7
                {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},//8
                {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},//9
                {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},//10
                {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},//11
                {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},//12
                {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},//13
                {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},//14
                {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},//15
                {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},//16
                {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},//17
                {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},//18
                {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},//19
                {0, 0, 0, 0, 0, 0, 0, 0, 0, 0} //20
        };
        Gracd.start();
    }

    // ÖNEMLÝ: Belirtilen pozisyondaki blok bounds'larýný hesapla
    std::vector<sf::FloatRect> BlokBoundslariniGetir(float offsetX = 0, float offsetY = 0) const {
        std::vector<sf::FloatRect> bloklar;

        for (size_t i = 0; i < matris.size(); i++) {
            for (size_t j = 0; j < matris[i].size(); j++) {
                if (matris[i][j] == 1) {
                    float blokX = x + offsetX + j * (bloklukBoyut + 1);
                    float blokY = y + offsetY + i * (bloklukBoyut + 1);

                    sf::FloatRect blokBounds({ blokX, blokY }, { bloklukBoyut, bloklukBoyut });
                    bloklar.push_back(blokBounds);
                }
            }
        }

        return bloklar;
    }

    // Geliþtirilmiþ çarpýþma kontrolü - offset parametreli
    bool CarpismaKontrol(const std::vector<sf::FloatRect>& engeller, float offsetX = 0, float offsetY = 0) const  {
        std::vector<sf::FloatRect> benimBloklarim = BlokBoundslariniGetir(offsetX, offsetY);

        for (const auto& benimBlok : benimBloklarim) {
            for (const auto& engel : engeller) {
                if (benimBlok.findIntersection(engel).has_value()) {
                    
                    return true; // Çarpýþma var
                }
            }
        }

        return false; // Çarpýþma yok
    }

    int myrand(int min, int max) {
        std::uniform_int_distribution<int> dist(min, max);
        return dist(gen);
       
    }

    void DortgenEkle(float px, float py, float gen, float uz) {
        
        sf::Vertex v1;
        v1.position = { px, py };
        v1.texCoords = { 0.f,0.f };
        v1.color = Renk;
        Tile.append(v1);

        sf::Vertex v2;
        v2.position = { px + gen,py };
        v2.texCoords = { bloklukBoyut,0.f };
        v2.color = Renk;
        Tile.append(v2);

        sf::Vertex v3;
        v3.position = { px,py + uz };
        v3.texCoords = { 0.f,bloklukBoyut };
        v3.color = Renk;
        Tile.append(v3);

        sf::Vertex v4;
        v4.position = { px + gen,py };
        v4.texCoords = { bloklukBoyut,0.f };
        v4.color = Renk;
        Tile.append(v4);

        sf::Vertex v5;
        v5.position = { px + gen,py + uz };
        v5.texCoords = { bloklukBoyut,bloklukBoyut };
        v5.color = Renk;
        Tile.append(v5);

        sf::Vertex v6;
        v6.position = { px,py + uz };
        v6.texCoords = { 0.f,bloklukBoyut };
        v6.color = Renk;
        Tile.append(v6);
    }

    void VertexOlustur() {
        Tile.clear();
        Sekilvec.clear();

        for (size_t i = 0; i < matris.size(); i++) {
            for (size_t j = 0; j < matris[i].size(); j++) {
                if (matris[i][j] == 1) {
                    DortgenEkle(
                        x + j * (bloklukBoyut + 1),
                        y + i * (bloklukBoyut + 1),
                        bloklukBoyut,
                        bloklukBoyut
                    );
                }
            }
        }
        Sekilvec.push_back(Tile);
    }

    void ISekilOlustur() {
        matris = { {1}, {1}, {1}, {1} };
        Renk = sf::Color::Cyan;
    }

    void OSekilOlustur() {
        matris = { {1, 1}, {1, 1} };
        Renk = sf::Color::Yellow;
    }

    void TSekilOlustur() {
        matris = { {0, 1, 0}, {1, 1, 1} };
        Renk = sf::Color::Magenta;
    }

    void SSekilOlustur() {
        matris = { {0, 1, 1}, {1, 1, 0} };
        Renk = sf::Color::Green;
    }

    void ZSekilOlustur() {
        matris = { {1, 1, 0}, {0, 1, 1} };
        Renk = sf::Color::Red;
    }

    void JSekilOlustur() {
        matris = { {1, 0, 0}, {1, 1, 1} };
        Renk = sf::Color::Blue;
    }

    void LSekilOlustur() {
        matris = { {0, 0, 1}, {1, 1, 1} };
        Renk = sf::Color(255, 165, 0);
    }

    void RastgeleSekilOlustur() {
        int sekilTipi = myrand(0, 6);
        switch (sekilTipi) {
        case 0: ISekilOlustur(); break;
        case 1: OSekilOlustur(); break;
        case 2: TSekilOlustur(); break;
        case 3: SSekilOlustur(); break;
        case 4: ZSekilOlustur(); break;
        case 5: JSekilOlustur(); break;
        case 6: LSekilOlustur(); break;
        default: ISekilOlustur(); break;
        }
    }

   

    // YENÝ: Tüm engelleri kabul eden hareket fonksiyonu
    void hareketGuvenlý(const std::vector<sf::FloatRect>& duvarlar,
        const std::vector<sf::VertexArray>& doluBloklar,float dt) {
        yatayTimer += dt;

        TusCd();
        if (Yerdemi || Tus) return;

        // Tüm engelleri birleþtir
        std::vector<sf::FloatRect> tumEngeller = duvarlar;
        for (const auto& va : doluBloklar) {
            tumEngeller.push_back(va.getBounds());
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) && yatayTimer >= yatayCd) {
            // Sol hareket kontrol
            if (!CarpismaKontrol(tumEngeller, -17.0f, 0)) {
                x -= 17.0f;
                VertexOlustur();
            }
            Tus = true;
            yatayTimer = 0;

            TusSaat.restart();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) && yatayTimer >= yatayCd) {
            // Sað hareket kontrol
            if (!CarpismaKontrol(tumEngeller, 17.0f, 0)) {
                x += 17.0f;
                VertexOlustur();
                yatayTimer = 0;

            }
            Tus = true;
            TusSaat.restart();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) && yatayTimer >= yatayCd) {
            // Aþaðý hareket kontrol

            if (!CarpismaKontrol(tumEngeller, 0, 12.0f)) {
                y += 17.0f;
                VertexOlustur();
                yatayTimer = 0;

            }
            
            
            Tus = true;
            TusSaat.restart();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
            DondurGuvenlý(tumEngeller);
            Tus = true;
            TusSaat.restart();
        }
    }

    void Dondur() {
        if (Yerdemi) return;

        int satir = matris.size();
        int sutun = matris[0].size();

        std::vector<std::vector<int>> yeniMatris(sutun, std::vector<int>(satir));

        for (int i = 0; i < satir; i++) {
            for (int j = 0; j < sutun; j++) {
                yeniMatris[j][satir - 1 - i] = matris[i][j];
            }
        }

        matris = yeniMatris;
        VertexOlustur();
    }

    // YENÝ: Güvenli dönüþ
    void DondurGuvenlý(const std::vector<sf::FloatRect>& engeller) {
        if (Yerdemi) return;

        // Eski matrisi sakla
        auto eskiMatris = matris;

        int satir = matris.size();
        int sutun = matris[0].size();

        std::vector<std::vector<int>> yeniMatris(sutun, std::vector<int>(satir));

        for (int i = 0; i < satir; i++) {
            for (int j = 0; j < sutun; j++) {
                yeniMatris[j][satir - 1 - i] = matris[i][j];
            }
        }

        matris = yeniMatris;

        // Döndükten sonra çarpýþma kontrolü
        if (CarpismaKontrol(engeller, 0, 0)) {
            // Çarpýþma varsa geri al
            matris = eskiMatris;
        }

        VertexOlustur();
    }

    void TusCd() {
        if (Tus) {
            if (TusSaat.getElapsedTime().asSeconds() >= cd) {
                Tus = false;
                TusSaat.restart();
            }
        }
    }

    // YENÝ: Blok bazlý çarpýþma ile gra - gelecek pozisyonu kontrol eder
    void gra(std::vector<sf::FloatRect> duvar,float graacd) {
        if (Yerdemi) return;

        float deltaY = 17.0f * zaman();
        dusmeTimer += graacd;

        if (dusmeTimer >= dusmeHizi)
        {
            dusmeTimer -= dusmeHizi; 
                // GELECEKTEKÝ pozisyonu kontrol et
                if (CarpismaKontrol(duvar, 0, 17)) {
                    Yerdemi = true;
                 //   y -= 17;
                    Isaretle();
                    RastgeleSekilOlustur();
                    VertexOlustur();
                    Yerdemi = false;
                    return;
                }

            // Güvenliyse hareket et
          //  if (GraCd()) {
                y += 17;
                VertexOlustur();
           // }
        }
    }

    static float zaman() {
        return Saat.restart().asSeconds();
    }

    void Isaretle() {
        // Her bloðu ayrý ayrý Doluvec'e ekle ve Dolu matrisine kaydet
        for (size_t i = 0; i < matris.size(); i++) {
            for (size_t j = 0; j < matris[i].size(); j++) {
                if (matris[i][j] == 1) {
                    // Bloðun gerçek koordinatlarý
                    float blokX = x + j * (bloklukBoyut + 1);
                    float blokY = y + i * (bloklukBoyut + 1);

                    // Dolu matrisindeki pozisyonu hesapla
                    // ArkaP matrisine göre: j=0 sol duvar, j=1-10 oyun alaný, j=11 sað duvar
                    int satir = static_cast<int>((blokY - 100) / (bloklukBoyut + 1));
                    int sutun = static_cast<int>((blokX - 200) / (bloklukBoyut + 1)) ; // -1 çünkü j=1'den baþlar

                    // Dolu matrisine iþaretle (0-20 satýr, 0-9 sütun)
                    if (satir >= 0 && satir < static_cast<int>(Dolu.size()) &&
                        sutun >= 0 && sutun < static_cast<int>(Dolu[0].size())) {
                        Dolu[satir][sutun] = 1;

                        // Bloðun matristeki pozisyonundan gerçek ekran koordinatlarýný hesapla
                        // ArkaP matrisinde j=1'den baþlýyor (j=0 sol duvar)
                        blokX = 200 + (sutun + 1) * (bloklukBoyut + 1);
                        blokY = 100 + satir * (bloklukBoyut + 1);
                    }

                    // Bu blok için ayrý bir VertexArray oluþtur
                    sf::VertexArray tekBlok(sf::PrimitiveType::Triangles);

                    // Bloðun rengi (beyaz yap)
                    sf::Color blokRenk = sf::Color::White;

                    // 6 vertex ekle (2 üçgen = 1 kare)
                    sf::Vertex v1;
                    v1.position = { blokX, blokY };
                    v1.color = blokRenk;
                    tekBlok.append(v1);

                    sf::Vertex v2;
                    v2.position = { blokX + bloklukBoyut, blokY };
                    v2.color = blokRenk;
                    tekBlok.append(v2);

                    sf::Vertex v3;
                    v3.position = { blokX, blokY + bloklukBoyut };
                    v3.color = blokRenk;
                    tekBlok.append(v3);

                    sf::Vertex v4;
                    v4.position = { blokX + bloklukBoyut, blokY };
                    v4.color = blokRenk;
                    tekBlok.append(v4);

                    sf::Vertex v5;
                    v5.position = { blokX + bloklukBoyut, blokY + bloklukBoyut };
                    v5.color = blokRenk;
                    tekBlok.append(v5);

                    sf::Vertex v6;
                    v6.position = { blokX, blokY + bloklukBoyut };
                    v6.color = blokRenk;
                    tekBlok.append(v6);

                    // Bu bloðu Doluvec'e ekle
                    Doluvec.push_back(tekBlok);
                }
            }
        }

        // Satýr silme kontrolü
        Sil();

        // Þekli yukarý taþý (yeni þekil için)
        x = 216;
        y = 100;
    }

    // YENÝ: Blok bazlý çarpma
    void Carp(sf::FloatRect engel) {
        std::vector<sf::FloatRect> benimBloklar = BlokBoundslariniGetir();

        for (const auto& blok : benimBloklar) {
            if (blok.findIntersection(engel).has_value()) {
                Yerdemi = true;
                Isaretle();
                RastgeleSekilOlustur();
                VertexOlustur();
                Yerdemi = false;
                return;
            }
        }
    }

   
     


    // YENÝ: Yan çarpýþma kontrolü
    bool yan(std::vector<sf::FloatRect> duvar) {
        if (Yerdemi) return true;
        return CarpismaKontrol(duvar);
    }
    void Sil() {
        for (int i = Dolu.size() - 1; i >= 0; i--) {  // Aþaðýdan yukarý kontrol et
            bool satirDolu = true;
            for (int j = 0; j < Dolu[i].size(); j++) {
                if (Dolu[i][j] == 0) {
                    satirDolu = false;
                    break;
                }
            }

            if (satirDolu) {
                
                SilinenS++;
                
                // 1) Bu satýrý sil
                for (int j = 0; j < 10; j++)
                    Dolu[i][j] = 0;

                // 2) Üst satýrlarý aþaðý kaydýr
                for (int k = i; k > 0; k--) {
                    Dolu[k] = Dolu[k - 1];
                }

                // Ýlk satýr sýfýr olsun
                Dolu[0] = std::vector<int>(10, 0);

                // 3) Doluvec'i güncelle
                SatirlariKaydir(i);

                // Ayný satýrý tekrar kontrol et (yukarýdan kayma olduðu için)
                i++;
            }
        }
    }

    void SatirlariKaydir(int silinenSatir)
    {
        std::vector<sf::VertexArray> yeniDoluvec;

        for (auto& va : Doluvec)
        {
            for (int i = 0; i < va.getVertexCount(); i += 6)
            {
                float minY = va[i].position.y;
                float maxY = va[i].position.y;

                for (int k = 1; k < 6; k++)
                {
                    minY = std::min(minY, va[i + k].position.y);
                    maxY = std::max(maxY, va[i + k].position.y);
                }

                int blokSatiri = (int)((minY - 100) / 17);

                //  Silinen satýrdaki blok -> ekleme
                if (blokSatiri == silinenSatir)
                {
                    continue;
                }
                
                //  Blok silinen satýrýn üstündeyse 1 satýr aþaðý indir
                sf::VertexArray yeniVA(sf::PrimitiveType::Triangles);

                for (int k = 0; k < 6; k++)
                {
                    sf::Vertex v = va[i + k];
                    if (blokSatiri < silinenSatir)
                    {
                        v.position.y += 17;
                    }
                    yeniVA.append(v);
                }

                yeniDoluvec.push_back(yeniVA);
            }
        }

        Doluvec = yeniDoluvec;
    }
    void Reset() {
        if (Tus)return;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::T)) {
            Tus = true;
            Doluvec.clear();
            Sekilvec.clear();
            for (size_t i = 0; i < Dolu.size(); i++) {
                for (size_t j = 0; j < Dolu[i].size(); j++) {
                    Dolu[i][j] = 0;
                }
            }
            RastgeleSekilOlustur();
            x = 216;
            y = 100;
            VertexOlustur();
            TusSaat.restart();
            SilinenS = 0;

        }
    }
    void GameOver() {
        bool x = false;
        for (size_t i = 0; i < 2; i++) {
            for (size_t j = 0; j < Dolu[i].size(); j++) {
                
                if (Dolu[i][j] == 1)
                    x = true;

            }
        }
        
        if(x){
        Doluvec.clear();
        Sekilvec.clear();
        SilinenS = 0;
        for (size_t i = 0; i < Dolu.size(); i++) {
            for (size_t j = 0; j < Dolu[i].size(); j++) {
                Dolu[i][j] = 0;
            }
        }
        RastgeleSekilOlustur();
        x = 216;
        y = 100;
        VertexOlustur();
        }
    }
    bool GraCd() {
        float dt = Gracd.getElapsedTime().asSeconds();
        if (dt > 0.45) {
            Gracd.restart();
            return true;
        }
        return false;
    }

    


};