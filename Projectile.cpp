#include "Projectile.h"
#include "Enemy.h"
#include "GameObject.h"
#include "Bunker.h"

std::vector<Projectile>Projectile::Player_Projectile;
std::vector<Projectile>Projectile::Enemy_Projectile;

// Initlizer list calls the base class constructor before the derived class constructors body executes.
Projectile::Projectile(int VX, int VY, int PX, int PY):Game_Object(VX, VY, PX, PY)
{

};

void Projectile::Projectile_Render(SDL_Renderer *renderer)
{

    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);

    SDL_Rect Projectile_Rect = 
    {
        get_Object_PositionX(),
        get_Object_PositionY(),
        Projectile_Width,
        Projectile_Height
    };

    SDL_RenderFillRect(renderer, &Projectile_Rect);
}

void Projectile::Projectile_Update_All()
{
    // Projectile is the type of each element 
    // &Laser_1 this variable is reference to the actual object
    // Player_projectile is the vector being traversed
    for(Projectile &Laser_1:Player_Projectile) // range based loop
    {
        Laser_1.Update_Position();
    }

    for(Projectile &Laser_2:Enemy_Projectile)
    {
        Laser_2.Update_Position();
    }
}

void Projectile::Projectile_Render_All(SDL_Renderer *renderer)
{
    for(Projectile &Laser_1:Player_Projectile)
    {
        Laser_1.Projectile_Render(renderer);
    }

    for(Projectile &Laser_2:Enemy_Projectile)
    {
        Laser_2.Projectile_Render(renderer);
    }
}

void Projectile::Projectile_Cleanup_All(SDL_Renderer *renderer)
{
    int Screen_Width;
    int Screen_Height;

    SDL_GetRendererOutputSize(renderer, &Screen_Width, &Screen_Height); // gets the acutal size of the rendering area

    // 'it' (iterator) is an object that allows you to traverse elements inside a container such as a vector
    // Player_Projectile.begin() returns an iterator pointing to the first elemnt and Player_Projectile.end() represents the stopping position of the iteration
    // it is the iterator and erase() returns an iterator pointing to next valid elemnt in this case its 'it'.
    // erase() can also remove element pointed to by the iterator.
    // auto tells Compiler to  deduce the varibale type. Here compiler determines that 'it' is a vector iterator
    for(auto it = Player_Projectile.begin(); it != Player_Projectile.end();) // creates an iterator pointing to the first projectile and checks whether it has reached its end
    {
        if(it->get_Object_PositionY() + it->Projectile_Height < 0) // checks until the whole projectile is gone out of the screen
        {
            it = Player_Projectile.erase(it); // removes the projectile which goes beyond the screen.
        }
        else
        {
            ++it; // moves iterator to the next projectile
        }
    }

    for(auto it = Enemy_Projectile.begin(); it != Enemy_Projectile.end();)
    {
        if(it->get_Object_PositionY() > Screen_Height)
        {
            it = Enemy_Projectile.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

int Projectile::Get_Enemy_Projectile_Count()
{
    return static_cast<int>(Enemy_Projectile.size()); // returns the no of projectile currently in the vector.
    // and static cast int basically turns that count into integer form.
    // This conversion is called type casting
}

bool Projectile::Projectile_Check_Player_Collision(int Player_X, int PLayer_Y)
{
    for(auto it = Enemy_Projectile.begin(); it != Enemy_Projectile.end();)
    {
        int Projectile_X = it->get_Object_PositionX();
        int Projectile_Y = it->get_Object_PositionY();

        bool Collision = Projectile_X  < Player_X + 40 && Projectile_X + it->Projectile_Width > Player_X && Projectile_Y < PLayer_Y + 40 && Projectile_Y + it->Projectile_Height > PLayer_Y;

        if(Collision) // If Collision successfull
        {
            Enemy_Projectile.erase(it); // Remove or Erase the projectile which hit an object
            return true;
        }
        ++it;
    }
    return false;
}

void Projectile::Projectile_Check_Collision()
{
    // Player  Projectile hitting Bunker and Enemy

    for(auto it = Player_Projectile.begin(); it != Player_Projectile.end();)
    {
        if(Bunker::Bunker_Check_Hit(it->get_Object_PositionX(), it->get_Object_PositionY(), it->Projectile_Width, it->Projectile_Height))
        {
            it = Player_Projectile.erase(it);
        }
        else if(Enemy::Enemy_Check_Hit(it->get_Object_PositionX(), it->get_Object_PositionY(), it->Projectile_Width, it->Projectile_Height))
        {
            it = Player_Projectile.erase(it);
        }
        else if(Enemy::UFO_Check_Hit(it->get_Object_PositionX(),it->get_Object_PositionY(),it->Projectile_Width,it->Projectile_Height))
        {
            it = Player_Projectile.erase(it);
        }
        else
        {
            ++it;
        }
    }

    // Enemy Projectile hitting Bunker

    for(auto it = Enemy_Projectile.begin(); it != Enemy_Projectile.end();)
    {
        if(Bunker::Bunker_Check_Hit(it->get_Object_PositionX(), it->get_Object_PositionY(), it->Projectile_Width, it->Projectile_Height))
        {
            it = Enemy_Projectile.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

void Projectile::Player_Laser(int PX, int PY)
{
    if(Player_Projectile.empty()) // checks whether the projectile vector is empty if empty then player can shoot if not empty then it cant shoot.
    {
        Player_Projectile.emplace_back(0, -6, PX, PY); // emplace_back constructs an object directly inside the vector with the given arguments.
    }
}

void Projectile::Enemy_Laser(int PX, int PY)
{
    Enemy_Projectile.emplace_back(0, 3, PX, PY); // there is no if statement with empty function because multiple enemy can shoot at the same time.
}

void Projectile::Projectile_Reset()
{
    Player_Projectile.clear();
    Enemy_Projectile.clear();
}