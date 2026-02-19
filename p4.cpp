#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include <optional>
#include <cmath>

using namespace std;

const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;
const int DISK_HEIGHT = 20;
const int BASE_Y = 500;

struct Move {
    int disk;
    int from;
    int to;
};

vector<Move> moves;
vector<int> rods[3];
int currentMove = 0;

bool isAnimating = false;
int animationPhase = 0;

sf::RectangleShape animatedDisk;
float targetX, targetY;
float speed = 100.0f;   // pixels per second

float rodX[3] = {200.f, 400.f, 600.f};

sf::Font font;

void generateMoves(int n, int from, int to, int aux) {
    if (n == 1) {
        moves.push_back({1, from, to});
        return;
    }
    generateMoves(n - 1, from, aux, to);
    moves.push_back({n, from, to});
    generateMoves(n - 1, aux, to, from);
}

void startNextMove() {
    if (currentMove >= moves.size()) return;

    Move m = moves[currentMove];

    int diskSize = rods[m.from].back();
    rods[m.from].pop_back();

    float width = diskSize * 30.f;
    animatedDisk.setSize({width, (float)DISK_HEIGHT});
    animatedDisk.setFillColor(sf::Color(100 + diskSize * 20, 50, 200));

    float startX = rodX[m.from] - width / 2.f;
    float startY = BASE_Y - rods[m.from].size() * DISK_HEIGHT;

    animatedDisk.setPosition({startX, startY});

    targetX = rodX[m.to] - width / 2.f;
    targetY = BASE_Y - rods[m.to].size() * DISK_HEIGHT - DISK_HEIGHT;

    isAnimating = true;
    animationPhase = 0;
}

void updateAnimation(float deltaTime) {
    if (!isAnimating) return;

    sf::Vector2f pos = animatedDisk.getPosition();
    float movement = speed * deltaTime;

    if (animationPhase == 0) {
        if (pos.y > 150.f)
            animatedDisk.move({0.f, -movement});
        else
            animationPhase = 1;
    }
    else if (animationPhase == 1) {
        if (std::abs(pos.x - targetX) > movement) {
            if (pos.x < targetX)
                animatedDisk.move({movement, 0.f});
            else
                animatedDisk.move({-movement, 0.f});
        } else {
            animationPhase = 2;
        }
    }
    else if (animationPhase == 2) {
        if (pos.y < targetY)
            animatedDisk.move({0.f, movement});
        else {
            rods[moves[currentMove].to].push_back(moves[currentMove].disk);
            currentMove++;
            isAnimating = false;
        }
    }
}

void drawRods(sf::RenderWindow& window) {
    for (int i = 0; i < 3; i++) {
        sf::RectangleShape rod({10.f, 300.f});
        rod.setFillColor(sf::Color::White);
        rod.setPosition({rodX[i] - 5.f, 200.f});
        window.draw(rod);
    }
}

void drawDisks(sf::RenderWindow& window) {
    for (int i = 0; i < 3; i++) {
        for (size_t j = 0; j < rods[i].size(); j++) {
            int diskSize = rods[i][j];
            float width = diskSize * 30.f;

            sf::RectangleShape disk({width, (float)DISK_HEIGHT});
            disk.setFillColor(sf::Color(100 + diskSize * 20, 50, 200));
            disk.setPosition({
                rodX[i] - width / 2.f,
                BASE_Y - (j + 1) * DISK_HEIGHT
            });
            window.draw(disk);
        }
    }
}

void drawLabels(sf::RenderWindow& window) {
    sf::Text startText(font, "Start", 24);
    startText.setFillColor(sf::Color::White);
    startText.setPosition({rodX[0] - 40.f, 160.f});

    sf::Text auxText(font, "Auxiliary", 24);
    auxText.setFillColor(sf::Color::White);
    auxText.setPosition({rodX[1] - 55.f, 160.f});

    sf::Text destText(font, "Destination", 24);
    destText.setFillColor(sf::Color::White);
    destText.setPosition({rodX[2] - 65.f, 160.f});

    window.draw(startText);
    window.draw(auxText);
    window.draw(destText);
}

int main() {
    int n;
    cout << "Enter number of disks: ";
    cin >> n;

    for (int i = n; i >= 1; i--)
        rods[0].push_back(i);

    generateMoves(n, 0, 2, 1);

    sf::RenderWindow window(
        sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}),
        "Tower of Hanoi Visualizer"
    );

    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
    cout << "Font failed to load!\n";
    return -1;
}


    sf::Clock clock;

    while (window.isOpen()) {

        float deltaTime = clock.restart().asSeconds();

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        if (!isAnimating && currentMove < moves.size())
            startNextMove();

        updateAnimation(deltaTime);

        window.clear(sf::Color::Black);

        drawRods(window);
      drawLabels(window);
        drawDisks(window);

        if (isAnimating)
            window.draw(animatedDisk);

        window.display();
    }

    return 0;
}
