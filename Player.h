#ifndef PLAYER_H
#define PLAYER_H

#include "GameObject.h"
#include <SDL2/SDL.h>

class Player : public Game_Object
{
    private:

    int Spawn_X; // Players Horizontal spawn Position
    int Spawn_Y; // Players Vertical spawn Position

    int Lives = 3; // Total Lives of the player

    Uint32 Last_Shot = 0; // Used to store the timestamp when the last projectile was shot by the player
    const Uint32 Shoot_Delay = 500; // Delay betwwen each projectile shot by the player

    bool Player_Alive = true; 

    Uint32 Death_Time = 0; // Used to store the SDL timestamp when the Player was hit with Enemy projectile
    const Uint32 Respawn_Delay  = 2500;

    public:
    
    Player(int VX, int VY, int PX, int PY); // Constructor for player

    bool Can_Shoot(); // Checks whether the player is allowed to shoot

    void Lose_Life(); // Decreases the life of the player when it is hit

    int Get_Lives() const; // Getter function which returns the currrent Lives of the Player

    void Player_Die(); // Checks if the palyer has died

    void Player_Respawn(); // Used to respawn the player

    bool Is_Alive() const; // Checks if the Player is Alive

    bool Should_Render() const; // Used to determine whether the player should Render on the Screen

    void Player_Reset(); // Used Reset the player
};

#endif