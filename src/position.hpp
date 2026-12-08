#pragma once
struct Position {
    int x;
    int y;

    Position(int x, int y) : x(x), y(y) {}

    //indice pour la suite, si x ou y est negatif, on sait que la position est hors du plateau = mort
};

//Deux petites notes pour plus tard : une position est aussi hors grille si x atteint la largeur ou y atteint 
//la hauteur ; et direction pourra devenir plus parlant qu’un entier quand tu choisiras comment représenter les directions.