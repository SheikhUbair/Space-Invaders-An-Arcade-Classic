#ifndef PROJECTILE_H
#define PROJECTILE_H

#include "GameObject.h"
#include <SDL2/SDL.h>
#include <vector>

class Projectile : public Game_Object
{
    private:
    
    int Projectile_Width = 4;
    int Projectile_Height = 8;

    static std::vector<Projectile>Player_Projectile; // vector Made For Player Projectile
    static std::vector<Projectile>Enemy_Projectile; //  Vector made for Enemy Projectile

    public:

    Projectile(int VX, int VY, int PX, int PY); // Projectile Constructor

    void Projectile_Render(SDL_Renderer *renderer); // Responsible for Rendering of individual projectile.

    static void Projectile_Update_All(); // Updates all Projectiles in the Game.

    static void Projectile_Render_All(SDL_Renderer *renderer); // Renders all Projectiles.

    static void Projectile_Cleanup_All(SDL_Renderer *renderer); // Cleaing up or destroying Projectiles which go off the screen

    static int Get_Enemy_Projectile_Count(); // Getter function used to get the value of How many Enemy Projectiles can be on the screen

    static bool Projectile_Check_Player_Collision(int Player_X, int Player_Y); // Check Collision of Projectile Shot by Enemies.

    static void Projectile_Check_Collision(); // Check Collision of Projectiles that hit the bunkers. 

    static void Player_Laser(int PX, int PY); 

    static void Enemy_Laser(int PX, int PY); 

    static void Projectile_Reset(); // Function to reset or remove all the Projectiles.

};

#endif