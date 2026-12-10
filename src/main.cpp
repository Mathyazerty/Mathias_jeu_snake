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
    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();

    // Cache le curseur pour éviter les clignotements pendant le redessin.
    terminal_ctrl::set_cursor_visibility(false);

    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();
    
    Position positionDep{3, 3};
    Grille g1 ={0,0};

    int choix{};
    do {
        std::cout << "Choix 1 : Petit (15x15)" << '\n';
        std::cout << "Choix 2 : Moyen (20x20)" << '\n';
        std::cout << "Choix 3 : Grand (30x20)" << '\n';
        std::cin >> choix;
        std::cout << "Choix invalide, veuillez choisir un chiffre entre 1 et 3" << '\n';
       
    } while (choix < 1 || choix > 3);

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
    

    Snake s1 ={positionDep, Direction::Right, 0};
    s1.body.push_back(Position{2, 3});
    s1.body.push_back(Position{1, 3});
    

    Position ancienneQueue = s1.body[s1.body.size() - 1];
    Position food = spawn_food(g1, s1);
    
 
    bool gameOver{false};
    while (gameOver == false)
    {
        if (s1.body[0].x == food.x && s1.body[0].y == food.y)
    {
        s1.score += 1;
        s1.body.push_back(ancienneQueue);
        std::cout << "Le snake a mangé la nourriture" << '\n';
        std::cout << "Le score du snake est de : " << s1.score << '\n';
        std::cout << s1.body.size() << '\n';
        food = spawn_food(g1, s1);
    }
    
        moveSnake(s1);
        draw(g1, s1, food);

        //verification si le snake est mort ou vivant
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

        if (gameOver == true)
        {
            std::cout << "Le snake est mort" << '\n';
            std::cout << "Le score du snake est de : " << s1.score << '\n';
        }
        
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
        
    }
    //Grille g1 ={8,6};


    //Test pour voir si le snake est bien initialisé
    // std::cout << s1.body.size() << '\n';
    // std::cout << s1.body[0].x << '\n';
    // std::cout << s1.body[0].y << '\n';
    

    //Test pour voir si dedans ou dehors de la grille
    // Position dedans{3, 2};
    // Position bord{0, 3};
    // Position dehors{-1, 3};

    // std::cout << std::boolalpha;
    // std::cout << g1.murOuPas(dedans) << '\n';
    // std::cout << g1.murOuPas(bord) << '\n';
    // std::cout << g1.murOuPas(dehors) << '\n';

    //location du corps du snake
    // std::cout << s1.body[0].x << '\n';
    // std::cout << s1.body[0].y << '\n';

    // std::cout << s1.body[1].x << '\n';
    // std::cout << s1.body[1].y << '\n';
    // std::cout << s1.body[2].x << '\n';
    // std::cout << s1.body[2].y << '\n';

}