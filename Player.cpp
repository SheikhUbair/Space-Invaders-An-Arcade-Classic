#include "Player.h"

Player::Player(int VX, int VY, int PX, int PY):Game_Object(VX, VY, PX, PY), Spawn_X(PX), Spawn_Y(PY)
{
};

bool Player::Can_Shoot()
{
    Uint32 Current_Time = SDL_GetTicks(); 

    if(Current_Time - Last_Shot >= Shoot_Delay)
    {
        Last_Shot = Current_Time;
        return true;
    }

    return false;
}

void Player::Lose_Life()
{
    if(Lives > 0)
    {
        Lives--;
    }
}

int Player::Get_Lives() const
{
    return Lives;
}

void Player::Player_Die()
{
    if(!Player_Alive)
    {
        return;
    }

    if(Lives > 0)
    {
        Lives--;
    }

    Player_Alive = false;
    Death_Time = SDL_GetTicks();
}

void Player::Player_Respawn()
{
    if(Player_Alive || Lives <= 0)
    {
        return;
    }

    if(SDL_GetTicks() - Death_Time >= Respawn_Delay)
    {
        Set_Object_Position(Spawn_X,Spawn_Y);
        Player_Alive = true;
    }
}

bool Player::Is_Alive() const
{
    return Player_Alive;
} 

bool Player::Should_Render() const
{
    if(Player_Alive)
    {
        return true;
    }

    Uint32 Elapsed_Time = SDL_GetTicks() - Death_Time; // Time passed since the player died

    if(Elapsed_Time >= Respawn_Delay)
    {
        return false;
    }

    return (Elapsed_Time / 150) % 2 == 0; // Blinking Of the PLayer when it gets hit by alertnating the render decision
}

void Player::Player_Reset()
{
    Set_Object_Position(Spawn_X, Spawn_Y);

    Lives = 3;
    Player_Alive = true;

    Last_Shot = 0;
    Death_Time = 0;
}