#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <memory>
#include <optional>
#include <algorithm>

#include "MainCharacter.h"
#include "Platform.h"
#include "Monster.h"
#include "Projectile.h"
#include "Background.h"

int main() {
    setlocale(LC_ALL, "RU");

    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Platformer Game");
    window.setFramerateLimit(60);

    sf::View camera(sf::Vector2f(400, 300), sf::Vector2f(800, 600));
    window.setView(camera);

    MainCharacter hero(400, 500);
    Background bg("assets/background_color_hills.png", 75.0f);

    std::vector<std::unique_ptr<Platform>> platforms;
    std::vector<std::unique_ptr<Monster>> monsters;

    for (int i = 0; i < 10; i++) {
        platforms.push_back(std::make_unique<Platform>(
            100 + i * 70, 550, PlatformType::Normal
        ));
    }

    platforms.push_back(std::make_unique<Platform>(900, 550, PlatformType::Normal));
    monsters.push_back(std::make_unique<Monster>(920, 550 - 48, MonsterType::Normal));
    platforms.push_back(std::make_unique<Platform>(1050, 550, PlatformType::Normal));

    platforms.push_back(std::make_unique<Platform>(1250, 550, PlatformType::Bonus, BonusType::Flight));
    platforms.push_back(std::make_unique<Platform>(1400, 500, PlatformType::Normal));
    platforms.push_back(std::make_unique<Platform>(1470, 450, PlatformType::Normal));
    platforms.push_back(std::make_unique<Platform>(1540, 550, PlatformType::Normal));

    platforms.push_back(std::make_unique<Platform>(1650, 550, PlatformType::Normal));
    platforms.push_back(std::make_unique<Platform>(1720, 500, PlatformType::Fake));
    platforms.push_back(std::make_unique<Platform>(1790, 550, PlatformType::Normal));
    platforms.push_back(std::make_unique<Platform>(1860, 500, PlatformType::Fake));
    platforms.push_back(std::make_unique<Platform>(1930, 550, PlatformType::Normal));

    platforms.push_back(std::make_unique<Platform>(2100, 550, PlatformType::Normal));
    platforms.push_back(std::make_unique<Platform>(2170, 500, PlatformType::Unstable));
    platforms.push_back(std::make_unique<Platform>(2240, 550, PlatformType::Normal));
    platforms.push_back(std::make_unique<Platform>(2310, 500, PlatformType::Unstable));
    platforms.push_back(std::make_unique<Platform>(2380, 550, PlatformType::Normal));

    platforms.push_back(std::make_unique<Platform>(2550, 550, PlatformType::Normal));
    monsters.push_back(std::make_unique<Monster>(2570, 550 - 48, MonsterType::Bonus, BonusType::Shield));
    platforms.push_back(std::make_unique<Platform>(2700, 550, PlatformType::Normal));

    platforms.push_back(std::make_unique<Platform>(2900, 550, PlatformType::Normal));
    platforms.push_back(std::make_unique<Platform>(2970, 500, PlatformType::Deadly));
    platforms.push_back(std::make_unique<Platform>(3040, 550, PlatformType::Normal));
    platforms.push_back(std::make_unique<Platform>(3110, 500, PlatformType::Deadly));
    platforms.push_back(std::make_unique<Platform>(3180, 550, PlatformType::Normal));

    platforms.push_back(std::make_unique<Platform>(3400, 550, PlatformType::Bonus, BonusType::Flight));

    platforms.push_back(std::make_unique<Platform>(3550, 550, PlatformType::Normal));
    platforms.push_back(std::make_unique<Platform>(3620, 500, PlatformType::Normal));
    platforms.push_back(std::make_unique<Platform>(3690, 450, PlatformType::Normal));
    platforms.push_back(std::make_unique<Platform>(3760, 400, PlatformType::Normal));

    platforms.push_back(std::make_unique<Platform>(3950, 550, PlatformType::Normal));
    monsters.push_back(std::make_unique<Monster>(3970, 550 - 48, MonsterType::Shooter, 1, 0, 2.0f, 10.0f, 2.0f));
    platforms.push_back(std::make_unique<Platform>(4100, 500, PlatformType::Normal));
    platforms.push_back(std::make_unique<Platform>(4170, 450, PlatformType::Normal));

    platforms.push_back(std::make_unique<Platform>(4350, 550, PlatformType::Normal));
    monsters.push_back(std::make_unique<Monster>(4370, 550 - 48, MonsterType::Deadly));
    platforms.push_back(std::make_unique<Platform>(4500, 550, PlatformType::Normal));

    platforms.push_back(std::make_unique<Platform>(4700, 550, PlatformType::Moving, 1, 0, 2.0f));
    platforms.push_back(std::make_unique<Platform>(4850, 550, PlatformType::Moving, -1, 0, 2.0f));
    platforms.push_back(std::make_unique<Platform>(5000, 550, PlatformType::Normal));

    platforms.push_back(std::make_unique<Platform>(5200, 550, PlatformType::Bonus, BonusType::Shield));
    platforms.push_back(std::make_unique<Platform>(5350, 550, PlatformType::Normal));

    for (int i = 0; i < 15; i++) {
        platforms.push_back(std::make_unique<Platform>(
            5600 + i * 70, 550, PlatformType::Normal
        ));
    }

    sf::Font font;
    font.openFromFile("assets/game_font.otf");

    sf::Text tutorialText(font, "", 26);
    tutorialText.setFillColor(sf::Color::White);
    tutorialText.setOutlineThickness(1.5f);
    tutorialText.setOutlineColor(sf::Color::Black);
    tutorialText.setPosition({ 10, 80 });

    sf::Text infoText(font, "", 20);
    infoText.setFillColor(sf::Color::White);
    infoText.setOutlineThickness(1.0f);
    infoText.setOutlineColor(sf::Color::Black);
    infoText.setPosition({ 10, 10 });

    sf::Text controlsText(font, "Controls: A/← = Left | D/→ = Right | SPACE/↑ = Jump/Fly | ESC = Exit", 16);
    controlsText.setFillColor(sf::Color(200, 200, 200));
    controlsText.setOutlineThickness(1.0f);
    controlsText.setOutlineColor(sf::Color::Black);
    controlsText.setPosition({ 10, 550 });

    sf::Text gameOverText(font, "GAME OVER\n\nPress ESC to exit", 40);
    gameOverText.setFillColor(sf::Color::Red);
    gameOverText.setOutlineThickness(2.0f);
    gameOverText.setOutlineColor(sf::Color::Black);
    gameOverText.setPosition({ 250, 250 });

    std::vector<std::unique_ptr<Projectile>> projectiles;
    projectiles.reserve(50);
    for (int i = 0; i < 50; i++) {
        projectiles.push_back(std::make_unique<Projectile>(0, 0, 0, 0));
    }

    float worldSpeed = 75.0f;
    sf::Clock clock;
    bool running = true;
    float score = 0.0f;

    while (window.isOpen() && running && hero.getActive()) {
        float deltaTime = clock.restart().asSeconds();
        score += deltaTime * 10;

        while (const std::optional<sf::Event> event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                running = false;
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                switch (keyPressed->code) {
                case sf::Keyboard::Key::Left:
                case sf::Keyboard::Key::A:
                    hero.moveLeft();
                    break;
                case sf::Keyboard::Key::Right:
                case sf::Keyboard::Key::D:
                    hero.moveRight();
                    break;
                case sf::Keyboard::Key::Up:
                case sf::Keyboard::Key::Space:
                    if (hero.getBonus() == BonusType::Flight) {
                        hero.flyJump();
                    }
                    else {
                        hero.performJump();
                    }
                    break;
                case sf::Keyboard::Key::Escape:
                    window.close();
                    running = false;
                    break;
                default:
                    break;
                }
            }

            if (const auto* keyReleased = event->getIf<sf::Event::KeyReleased>()) {
                switch (keyReleased->code) {
                case sf::Keyboard::Key::Left:
                case sf::Keyboard::Key::A:
                case sf::Keyboard::Key::Right:
                case sf::Keyboard::Key::D:
                    hero.moveStop();
                    break;
                default:
                    break;
                }
            }
        }

        for (auto& plat : platforms) {
            plat->setPosition(plat->getX() - worldSpeed * deltaTime, plat->getY());
        }
        for (auto& monst : monsters) {
            monst->setPosition(monst->getX() - worldSpeed * deltaTime, monst->getY());
        }
        for (auto& proj : projectiles) {
            if (proj->getActive()) {
                proj->setPosition(proj->getX() - worldSpeed * deltaTime, proj->getY());
            }
        }

        platforms.erase(std::remove_if(platforms.begin(), platforms.end(),
            [](const auto& p) { return !p->getActive() || p->getX() < -200; }), platforms.end());
        monsters.erase(std::remove_if(monsters.begin(), monsters.end(),
            [](const auto& m) { return m->getX() < -200; }), monsters.end());

        if (platforms.empty() || platforms.back()->getX() < 6000) {
            float newX = platforms.empty() ? 6100 : platforms.back()->getX() + 70;
            platforms.push_back(std::make_unique<Platform>(newX, 550, PlatformType::Normal));

            if (rand() % 5 == 0) {
                platforms.push_back(std::make_unique<Platform>(newX + 200, 500, PlatformType::Normal));
            }
            if (rand() % 8 == 0) {
                monsters.push_back(std::make_unique<Monster>(newX + 150, 550 - 48, MonsterType::Normal));
            }
        }

        for (auto& plat : platforms) plat->updateData(deltaTime, hero);
        for (auto& monst : monsters) monst->updateData(deltaTime, hero, projectiles);
        for (auto& proj : projectiles) proj->updateData(deltaTime, hero);

        hero.updateData(deltaTime, platforms, monsters, projectiles);
        bg.updateData(deltaTime);

        float heroX = hero.getX();

        std::string info = "HP: " + std::to_string(hero.getHP()) + "/4\n"
            + "Score: " + std::to_string((int)score);

        if (hero.getBonus() != BonusType::None) {
            switch (hero.getBonus()) {
            case BonusType::Shield:
                info += "\nBonus: SHIELD (invincible)";
                break;
            case BonusType::Flight:
                info += "\nBonus: FLIGHT (press SPACE to fly)";
                break;
            case BonusType::SuperJump:
                info += "\nBonus: SUPER JUMP";
                break;
            default:
                break;
            }
        }
        infoText.setString(info);

        window.clear(sf::Color(50, 100, 200));
        bg.draw(window);
        for (auto& plat : platforms) plat->draw(window);
        for (auto& monst : monsters) monst->draw(window);
        for (auto& proj : projectiles) proj->draw(window);
        hero.draw(window);

        window.setView(window.getDefaultView());
        window.draw(tutorialText);
        window.draw(infoText);
        window.draw(controlsText);
        window.setView(camera);
        window.display();

        if (!hero.getActive()) {
            sf::Clock waitClock;
            while (waitClock.getElapsedTime().asSeconds() < 3.0f) {
                window.clear(sf::Color::Black);
                window.setView(window.getDefaultView());
                window.draw(gameOverText);
                window.display();

                while (const std::optional<sf::Event> event = window.pollEvent()) {
                    if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                        if (keyPressed->code == sf::Keyboard::Key::Escape) {
                            running = false;
                            break;
                        }
                    }
                }
            }
            break;
        }
    }

    return 0;
}