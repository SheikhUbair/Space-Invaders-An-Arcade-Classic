#ifndef BUNKER_H
#define BUNKER_H

#include <SDL2/SDL.h>
#include <vector>

class Bunker
{
    private:

    static const int Rows = 8;
    static const int Columns = 12;

    bool Block[Rows][Columns]; // boolean array

    static std::vector<Bunker> Bunkers; // vector Bunkers

    int Block_Width = 5;
    int Block_Height = 5;

    int Pos_X;
    int Pos_Y;

    public:

    Bunker(int PX, int PY);

    void Bunker_Render(SDL_Renderer *renderer);

    static void Bunker_Initialize(SDL_Renderer *renderer);

    static void Bunker_Render_All(SDL_Renderer *renderer);

    static void Bunker_Destroy_All();

    static bool Bunker_Check_Hit(int Projectile_X, int Projectile_Y, int Projectile_Width, int Projectile_Height);

    static bool Bunker_Check_Alien_Reach(int Alien_Bottom);
};

#endif