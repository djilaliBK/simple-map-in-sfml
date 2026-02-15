#include <SFML/Graphics.hpp>
#include <vector>

int main() {

    const int windowWidth = 800;
    const int windowHeight = 600;
    sf::RenderWindow window(sf::VideoMode(windowWidth, windowHeight), "Seamless Pixel Map");
    window.setFramerateLimit(60);


    sf::Texture grassTex, dirtTex, treeTex;
    if (!grassTex.loadFromFile("tile_0001.png") ||
        !dirtTex.loadFromFile("tile_0025.png") ||
        !treeTex.loadFromFile("tile_0004.png")) {
        return -1;
    }

    float originalTileSize = grassTex.getSize().x;

    int tilesX = 20;
    int tilesY = 15;


    float scaleX = (float)windowWidth / (tilesX * originalTileSize);
    float scaleY = (float)windowHeight / (tilesY * originalTileSize);
    float finalTileSize = originalTileSize * scaleX;
        std::vector<std::vector<int>> map(tilesY, std::vector<int>(tilesX, 0));


    for(int x = 0; x < tilesX; x++) map[tilesY/2][x] = 1;

    sf::Sprite sprite;

    grassTex.setSmooth(false);
    dirtTex.setSmooth(false);
    treeTex.setSmooth(false);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();
        }

        window.clear();

        for (int y = 0; y < tilesY; y++) {
            for (int x = 0; x < tilesX; x++) {


                if (map[y][x] == 0) sprite.setTexture(grassTex);
                else if (map[y][x] == 1) sprite.setTexture(dirtTex);


                sprite.setScale(scaleX, scaleY);


                sprite.setPosition(x * finalTileSize, y * finalTileSize);

                window.draw(sprite);


                if ((x + y) % 7 == 0 && map[y][x] == 0) {
                    sprite.setTexture(treeTex);
                    window.draw(sprite);
                }
            }
        }

        window.display();
    }

    return 0;
}
