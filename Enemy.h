#ifndef ENEMY_H // Header Guards
#define ENEMY_H // Purpose is to prevent the same header file from being included multiple times in a single compilation unit

#include <SDL2/SDL.h>
#include "GameObject.h"
#include "Bunker.h"

class Enemy : public Game_Object // Inheritance
{
    private: // Access Specifier

    static const int Total_rows = 5; // Const means do no change the vale or the vale cannot be changed
    static const int Total_columns = 13; // static means keep one shared copy alive for the whole program.
    static const int No_of_Enemy = 3; // No of Enemies Type
    // So Combining static and const creates a singke unchangeable value that isnt recreated over and over.

    SDL_Renderer *renderer; // Pointer to SDL renderer.
    SDL_Texture *Enemy_Texture = nullptr; // Pointer to an SDL Texture and nullptr basically means the pointer is pointing to no valid object.
    SDL_Rect Enemy_hitbox = {0, 0, 32, 24}; // hitbox is an invisible rectangle used for Collision detection

    bool Enemy_Alive = true; // tracker to check if enemy is alive or not.
    int Enemy_Score = 10;

    int Original_Pos_X = 0;
    int Original_Pos_Y = 0;// will be used to calculate the position of each alien in the movement

    static int Formation_X; // stores the horizontal movement offset of the entire formation
    static int Formation_Y; // stores the vertical movement offset of the entire formation
    static int Direction; // Determine whether the formation moves left or right
    // we have made these three static because the values need to be shared among the whole formation and not just a single alien in the formation.

    public:

    Enemy(SDL_Renderer *renderer, SDL_Texture *texture, int VX, int VY, int PX, int PY, int Points);
    // Enemy Constructor

    int get_Enemy_Width() const; // getter function used to return the value from private .
    // and const at the end here is used this makes sure that the fucntion will not modfiy the internal values of an enemy.

    void Enemy_Render(); // Used to render Enemies it is not static since we have work on individual enemies.

    static bool Enemy_Initilize(SDL_Renderer *renderer); // Used to Initilize the whole enemy system.
    static void Enemy_Render_Formation(); // Renders Enemy Formation
    static void Enemy_Update_Formation(); // Updates the Formation of Enemies i.e makes them appear one by one.
    static void Enemy_Cleanup(); // Used to destroy the enemies and release the used up resources.
    static void Enemy_Shoot(); // Used to handle shooting of lasers from the enemies.
    void Enemy_Kill(); // When an Enemy is hit this function updates it to dead.

    static bool Enemy_All_Dead();

    static bool Enemy_Check_Hit(int Projectile_X, int Projectile_Y, int Projectile_Width, int Projectile_Height); // Collision checker for appeared Aliens.

    static void Enemy_Check_Bunker_Reach(); // Used to check if Enemies have reached the Bunker

    static bool Enemy_Check_Player_Collision(int Player_X, int Player_Y); // Used to check Collision of Enemies with player.

    static void Enemy_Formation_Movement(); // Controls the movement of the Formation.

    void UFO_Render();

    static void Enemy_Ufo(SDL_Renderer *renderer);

    static void Enemy_Ufo_Cleanup();

    static void Enemy_Ufo_Reset();

    static bool UFO_Check_Hit(int X, int Y, int W, int H);

    static int Current_Score; // Used for Current Score

    static int Get_Score() // getter function used to get the value of Current Score.
    {
        return Current_Score;
    }

    bool Is_Alive() const; // checks whether an individual enemy is alive.

    static void Enemy_Reset(); // Used to reset the enemy system

    private :
    static SDL_Texture *Alien_Textures[No_of_Enemy]; // static array containing pointers to Textures of Aliens
};

#endif