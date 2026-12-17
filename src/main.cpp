#include <iostream>
#include "grille.hpp"
#include "snake.hpp"
#include "random.hpp"
#include "position.hpp"
#include<thread>
#include<chrono>

#include <terminal_ctrl.hpp>

Position spawn_food(const Grille& grille, const Snake& snake)
{
    int food_spawnX{};
    int food_spawnY{};
    bool nourritureOccupee{};

    do {
        food_spawnX = random_int(1, grille.width - 1);
        food_spawnY = random_int(1, grille.height - 1);

        nourritureOccupee = false;
        for (int i = 0; i < snake.body.size(); ++i)
        {
            if (food_spawnX == snake.body[i].x && food_spawnY == snake.body[i].y)
            {
                nourritureOccupee = true;
            }
        }
    } while (nourritureOccupee);

    return Position{food_spawnX, food_spawnY};

}

void draw(Grille& grille, const Snake& snake, const Position& food)
{

    for (int y = 0; y < grille.height; ++y)
    {
        for (int x = 0; x < grille.width; ++x)
        {

            bool corpsIci{false};

            for (int i = 1; i < snake.body.size(); ++i)
            {
                if (snake.body[i].x == x && snake.body[i].y == y)
                {
                    corpsIci = true;
                }
            }

            if (grille.murOuPas(Position{x, y}) == true)
            {
                std::cout << '#';
            }
            else if(snake.body[0].x == x && snake.body[0].y == y)
            {
                std::cout << '8';
            }
            else if(corpsIci == true)
            {
                std::cout << '0';
            }

            else if(food.x == x && food.y == y)
            {
                std::cout << '@';

            }
            else
            {
                std::cout << ' ';
            }
        }
        std::cout << '\n';
        
    }
    
}

int main()
{   
    terminal_ctrl::clear_screen();
    
    Position positionDep{3, 3};
    Grille g1 ={0,0};

    int choix{};
    do {
        std::cout << "Choisissez votre taille de grille"<< '\n';
        std::cout << "Choix 1 : Petit (15x15)" << '\n';
        std::cout << "Choix 2 : Moyen (20x20)" << '\n';
        std::cout << "Choix 3 : Grand (30x20)" << '\n';
        std::cin >> choix;
        
       
    } while (choix < 1 || choix > 3);

    if (choix < 1 || choix > 3)
    {
        std::cout << "Choix invalide, veuillez choisir un chiffre entre 1 et 3" << '\n';
    }
   
    terminal_ctrl::clear_screen();

    if (choix == 1)
    {
        g1 = {15, 15};
    }
    else if (choix == 2)
    {
        g1 = {20, 20};
    }
    else
    {
        g1 = {30, 20};
    }


    // Cache le curseur pour éviter les clignotements pendant le redessin.
    terminal_ctrl::set_cursor_visibility(false);

    Snake s1 ={positionDep, Direction::Right, 0};
    s1.body.push_back(Position{2, 3});
    s1.body.push_back(Position{1, 3});

    int choixtouches{};
    do {
        std::cout << "Choisissez vos touches directionnelles :"<< '\n';
        std::cout << "Choix 1 : fleches directionelles" << '\n';
        std::cout << "Choix 2 : WASD" << '\n';
        std::cout << "Choix 3 : ZQSD" << '\n';
        std::cin >> choixtouches;
        
       
    } while (choixtouches < 1 || choixtouches > 3);
    
    if (choix < 1 || choix > 3)
    {
        std::cout << "Choix invalide, veuillez choisir un chiffre entre 1 et 3" << '\n';
    }

    terminal_ctrl::clear_screen();
    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();

    
    Position food = spawn_food(g1, s1);
    
 
    bool gameOver{false};
    bool pause{false};
    while (gameOver == false)
    {
        while (std::optional<terminal_ctrl::KeyCode> const key { terminal_ctrl::get_key_non_blocking() }) {
            if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
                gameOver = true;
            }
             if (*key == terminal_ctrl::KeyCode::KEY_p) {
                pause = !pause;
            
            }
           
            else{
                
                if (choixtouches == 1)
                {
                    if (*key == terminal_ctrl::KeyCode::KEY_UP) {
                        s1.direction = Direction::Up;
                    }
                    if (*key == terminal_ctrl::KeyCode::KEY_DOWN) {
                        s1.direction = Direction::Down;
                    }
                    if (*key == terminal_ctrl::KeyCode::KEY_LEFT) {
                        s1.direction = Direction::Left;
                    }
                    if (*key == terminal_ctrl::KeyCode::KEY_RIGHT) {
                        s1.direction = Direction::Right;
                    }
                }
                else if (choixtouches == 2)
                {
                    if (*key == terminal_ctrl::KeyCode::KEY_w) {
                        s1.direction = Direction::Up;
                    }
                    if (*key == terminal_ctrl::KeyCode::KEY_s) {
                        s1.direction = Direction::Down;
                    }
                    if (*key == terminal_ctrl::KeyCode::KEY_a) {
                        s1.direction = Direction::Left;
                    }
                    if (*key == terminal_ctrl::KeyCode::KEY_d) {
                        s1.direction = Direction::Right;
                    }
                }
                else
                {
                    if (*key == terminal_ctrl::KeyCode::KEY_z) {
                        s1.direction = Direction::Up;
                    }
                    if (*key == terminal_ctrl::KeyCode::KEY_q) {
                        s1.direction = Direction::Left;
                    }
                    if (*key == terminal_ctrl::KeyCode::KEY_s) {
                        s1.direction = Direction::Down;
                    }
                    if (*key == terminal_ctrl::KeyCode::KEY_d) {
                        s1.direction = Direction::Right;
                    }
                }
            }
        }
        if (!pause){   
            Position ancienneQueue = s1.body[s1.body.size() - 1];
            moveSnake(s1);
            if (s1.body[0].x == food.x && s1.body[0].y == food.y)
            {
            s1.score += 1;
            s1.body.push_back(ancienneQueue);
            food = spawn_food(g1, s1);
            }
        

            if (g1.murOuPas(s1.body[0]))
            {
                gameOver = true;
            }
            for (auto i = s1.body.size(); i > 1; --i)
            {
                if (s1.body[0].x == s1.body[i - 1].x && s1.body[0].y == s1.body[i - 1].y)
                {
                    gameOver = true;
                }
            }
            

        }
        
        
        terminal_ctrl::set_cursor_position(1, 1);
        draw(g1, s1, food);

        int vitessevar{150 - s1.score * 10};
        if (vitessevar < 40)
        {
            vitessevar = 40;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(vitessevar));

        if (pause)
        {
            std::cout << "PAUSE" << '\n';
        }
        else{
            std::cout << "               " << '\n';
        }
        
        
    }
    if (gameOver == true)
        {
            std::cout << "Le snake est mort" << '\n';
            std::cout << "Le score du snake est de : " << s1.score << '\n';
        }
    terminal_ctrl::restore_default_attributes();
    terminal_ctrl::set_cursor_visibility(true);

}