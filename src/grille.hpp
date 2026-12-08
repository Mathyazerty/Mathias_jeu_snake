#pragma once 
#include "position.hpp"

struct Grille{
    int height;
    int width;
    
    
    Grille(int width, int height) : width{width}, height{height} {}

    bool murOuPas(Position position)
    {
        if (position.x <= 0  || position.x >= width || position.x == width-1 || position.y <= 0 || position.y >= height || position.y == height-1)
        {
            return(true);
        }
            return(false);
    
    }
};


