#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include "Enemy.h"
#include "Projectile.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
using namespace std;

SDL_Texture *Enemy::Alien_Textures[No_of_Enemy] = {nullptr}; // Alien Textures

static std::vector<Enemy> Enemies; // Enemy vector 


static int Current_Alien = 0; // tracks how many enemies are visible.
static Uint32 Last_Alien_Time = 0; // stores the timestamp of  previous appearance of an alien
static const Uint32 Alien_Appear_Delay = 30; // Specifies the delay  between appearance of aliens

static SDL_Texture *UFO_Texture = nullptr;
static Enemy *UFO = nullptr;
static Uint32 Next_Spawn_Time = 0; // Used for the next time the UFO needs to appear.

int Enemy::Formation_X = 0; // horizontal movement of formation
int Enemy::Formation_Y = 0; // vectical movement of formation
int Enemy::Direction = 1; // Direction of formation
int Enemy::Current_Score = 0; // Score of Player

// Constructor for Enemy . The Game_Object in the end is a constructor initializer list. It calls the game_object constructor before body of Enemy constrcutor Executs
Enemy::Enemy(SDL_Renderer *renderer, SDL_Texture *texture,int VX, int VY, int PX, int PY,int Points):Game_Object(VX, VY, PX, PY)
{ 
    // this is a pointer to the current object being constructed
    // this->renderer refers to the member variable
    // renderer refers to the Parameter in the constructor
    // So we are assigining the Parameter value to the member variable.
    this->renderer = renderer;
    Enemy_Texture = texture;
    Original_Pos_X = PX;
    Original_Pos_Y = PY;

    Enemy_Score = Points; // Differernt enemies will award different points.
};

bool Enemy::Is_Alive() const
{
    return Enemy_Alive;
}

int Enemy::get_Enemy_Width() const
{
    return Enemy_hitbox.w;
}

void Enemy::Enemy_Render()
{
 if(!Enemy_Alive)
 {
  return;
 }

 int Current_X = Original_Pos_X + Formation_X; // Current Hoizontal Position of Alien
 int Current_Y = Original_Pos_Y + Formation_Y; // Current Vertical Position of Alien


  SDL_Rect Enemy_Destination = // This Defines where the ALien should Appear on the Screen.
 {
  Current_X,
  Current_Y,
  Enemy_hitbox.w,
  Enemy_hitbox.h
 };

 SDL_RenderCopy(renderer, Enemy_Texture, nullptr, &Enemy_Destination); // Rendering the Texture. and nullptr is the source rectangle here
 // it is Source rectangle because we are telling SDL to use the whole texture instead a portion of it.
}

bool Enemy::Enemy_Initilize(SDL_Renderer *renderer) //Stores The PNG names in a char array then loads PNG into SDL texture and checks if they load correctly or not
{
    const char *Alien_Name[] = // array of 3 character string pointers
    {
        "Enemy_Alien_30.png",
        "Enemy_Alien_20.png",
        "Enemy_Alien_10.png"
    };

    for(int i = 0; i < No_of_Enemy; i++)
    {
        Alien_Textures[i] = IMG_LoadTexture(renderer,Alien_Name[i]);

        if(Alien_Textures[i] == nullptr) // checks whether the loading of texture has failed
        {
            cout << "Failed to Load Alien Texture" << IMG_GetError() << endl;
            Enemy_Cleanup();
            return false;
        }
    }

    const int Start_X = 40; // Starting Horizontal postion of the Formation.
    const int Start_Y = 70; // Starting Vertical position of the Formation.

    const int Alien_Width = 32; // Width of Alien
    const int Alien_Height = 24; // Height of Alien

    const int Horizontal_Gap = 12; // Gap between each row of Formation.
    const int Vertical_Gap = 16; //  Gap between each column of FOrmation.

    for(int rows = 0; rows < Total_rows; rows++)
    {
        for(int columns = 0; columns < Total_columns; columns++)
        {
            int PX = Start_X + columns * (Alien_Width + Horizontal_Gap); // Horizontal Position of each Alien.
            int PY = Start_Y + rows * (Alien_Height + Vertical_Gap); // Vertical Position of each Alien.
            int Alien_Type = rows / 2; // Used to determine which Alien out of the three comes in which row.

            int Alien_Points; // Points for killing Aliens

            // Assiging Points according to rows
            if(rows < 2) 
            {
                Alien_Points = 30;
            }
            else if(rows < 4)
            {
                Alien_Points = 20;
            }
            else 
            {
                Alien_Points = 10;
            }

            // Adding Enemies to the vector
            Enemies.emplace_back(renderer,Alien_Textures[Alien_Type],0,0,PX,PY,Alien_Points);
            // we use 0,0 for velocity of Alien beacuse they are not moving individually instead their position is controlled through Formaton_X and Y
        }
    }

    return true; // Indicates that initilisation was completed Successfully
}

void Enemy::Enemy_Render_Formation() // Renders the Formation of Aliens.
{
    for(int i = 0 ; i < Current_Alien ; i++)
    {
        Enemies[i].Enemy_Render();
    }
}

void Enemy::Enemy_Update_Formation() // Makes the Aliens in the Formation Appear one by one.
{
    //Enemies.size() returns the number of elements in the vector. However its return type is an unsigned integer type.
    // so static_cast<int>(Enemies.size()) explicity coverts it to an integer.
    if(Current_Alien < static_cast<int>(Enemies.size()))
    {
        // SDL_GetTicks() returns the number of miliseconds the SDL was initlized or since the SDL timer started.
        // Last_Alien_Time represents the number of milisceonds when the last Alien appeared.
        // Alien_Appear_Delay is the offset between the appear of each Alien.
        if(SDL_GetTicks() - Last_Alien_Time >= Alien_Appear_Delay)
        {
            Current_Alien++; // Increase the number of visible enemies by one.
            Last_Alien_Time = SDL_GetTicks(); // record the current time of Appearance
        }
    }
    
}

void Enemy::Enemy_Cleanup() // Cleaning up Textures
{
    for(int i = 0; i < No_of_Enemy ; i++)
    {
        if(Alien_Textures[i] != nullptr)
        {
            SDL_DestroyTexture(Alien_Textures[i]);
            Alien_Textures[i] = nullptr;
        }
    }
}

void Enemy::Enemy_Shoot() // Shooting Mechanism of Aliens but only the Aliens in the Front can shoot.
{
    // Checks whether all 65 enemies have appeared.
    if(Current_Alien < Total_rows * Total_columns)
    {
        return;
    }

    static Uint32 Last_Shot = 0; // When was the last Laser Fired by an Alien
    const Uint32 Shoot_Delay = 1000; // Means another laser can only be shot after 1 second.

    Uint32 Current_Time = SDL_GetTicks(); // Current time of a fire being shot.

    // if one second has passed the function continues 
    if(Current_Time - Last_Shot < Shoot_Delay)
    {
        return;
    }

    // Vector of Enemy pointers
    std::vector<Enemy*> Eligibile_Enemies; // using pointers to access the Enemies in the vector without creating copies of them

    // Enemy &ALien means that Alien is a reference to the actual object 
    for(Enemy &Alien : Enemies) // skips dead enemies
    {
        if(!Alien.Is_Alive()) // if enemy is dead, skip rest of the current iteration.
        {
            continue;
        }

        // Finding the Aliens Index
        // &Alien gives the address of the Current Enemy.
        // &Enemies[0] gives the address of the first Enemy
        // Alien index tells you the Current Aliens position in the vector
        int Alien_Index = &Alien - &Enemies[0];

        // Check whether an Alien is Blocked

        bool Alien_Blocked = false;

        for(int i = Alien_Index + Total_columns; i < static_cast<int>(Enemies.size()); i += Total_columns)
        {
            if(Enemies[i].Is_Alive())
            {
                Alien_Blocked = true;
                break;
            }
        }

        // if the ALine is Alive and no living alien exits below it in the same column its address is added to your eligibale list
        if(!Alien_Blocked)
        {
            Eligibile_Enemies.push_back(&Alien); // adds the address of the current alien which are in front.
        }
    }

    // This means if no eligible aliens are there then no one will shoot and if enemies do shoot not more than 5 lasers should be on the screen.
     if(Eligibile_Enemies.empty() || Projectile::Get_Enemy_Projectile_Count() >= 5)
      {
        return;
      }

     // rand() generates a pseudo random integer and % operator restricts the result to the valid range of indices
     int Random_Index = rand() % Eligibile_Enemies.size(); 

     Enemy *Shooter = Eligibile_Enemies[Random_Index]; // Stores pointer to the randomly selected alien.

     int Shoot_X = Shooter->Original_Pos_X + Formation_X + (Shooter->Enemy_hitbox.w - 4) / 2; // calculates the aliens current horizontal position
     int Shoot_Y = Shooter->Original_Pos_Y + Formation_Y + Shooter->Enemy_hitbox.h; // calculates the aliens current vertical position.

     Projectile::Enemy_Laser(Shoot_X,Shoot_Y); // Calls Projectile class to create an enemy laser at those coordinates

     Last_Shot = Current_Time; // Records the Time of the shot.
}

void Enemy::Enemy_Kill() // When an Enemy is hit this function marks the enemy as dead.
{
    Enemy_Alive = false;
}

bool Enemy::Enemy_All_Dead()
{
    for(const auto &Enemy : Enemies)
    {
        if(Enemy.Enemy_Alive)
        {
            return false;
        }
    }
    return true;
}

// Checking Collisions against enemeis that have already appeared.

bool Enemy::Enemy_Check_Hit(int Projectile_X, int Projectile_Y, int Projectile_Width, int Projectile_Height)
{
    for(int i = 0; i < Current_Alien; i++)
    {
        Enemy &Alien = Enemies[i];

        if(!Alien.Is_Alive())
        {
            continue;
        }

        int Alien_X = Alien.Original_Pos_X + Formation_X; // Enemy Current Horizontal Screen Coordindates
        int Alien_Y = Alien.Original_Pos_Y + Formation_Y; // Enemy  Current Vertical Screen Coordindates

        // AABB Collision (Axis Aligned Bounded Box)
        bool Collision = Projectile_X < Alien_X + Alien.Enemy_hitbox.w && Projectile_X + Projectile_Width > Alien_X && Projectile_Y < Alien_Y + Alien.Enemy_hitbox.h && Projectile_Y + Projectile_Height > Alien_Y;

        if (Collision) // if collision occurs
        {
            Current_Score += Alien.Enemy_Score; // Enemies Score is added to the Current Score.
            Alien.Enemy_Kill(); // That Enemy is marked as dead.
            return true; // Function returns true to report a collision.
        }
    }
    return false; // if no collision is detected then the function returns false.
}

void Enemy::Enemy_Check_Bunker_Reach() // Checking whether the Aliens have reached the Bunkers.
{
    // We want to find the bottom most edge among all living Aliens.
    // We initilize it to -1 to indicate that we havent found the Bottom of a living alien yet.
    int Lowest_Alien_Bottom = -1;

    for(int i = 0; i < Current_Alien; i++) // check only Aliens which have appread
    {
        Enemy &Alien = Enemies[i];

        if(!Alien.Is_Alive()) // Dead Aliens are ignored
        {
            continue;
        }

        int Alien_Bottom = Alien.Original_Pos_Y + Formation_Y + Alien.Enemy_hitbox.h; // Each living aliens bottom edge

        if(Alien_Bottom > Lowest_Alien_Bottom) 
        {
            Lowest_Alien_Bottom = Alien_Bottom; // find lowest living alien
        }
    }

    if(Lowest_Alien_Bottom != -1)
    {
        Bunker::Bunker_Check_Alien_Reach(Lowest_Alien_Bottom); // pass its bottom coordinate into bunker class
    }
}

bool Enemy::Enemy_Check_Player_Collision(int Player_X , int Player_Y)
{
    for(int i = 0; i < Current_Alien; i++)
    {
        Enemy &Alien = Enemies[i];

        if(!Alien.Is_Alive())
        {
            continue;
        }

        int Alien_X = Alien.Original_Pos_X + Formation_X ;
        int Alien_Y = Alien.Original_Pos_Y + Formation_Y ;

        bool Collision = Player_X < Alien_X + Alien.Enemy_hitbox.w && Player_X  + 40 > Alien_X && Player_Y < Alien_Y + Alien.Enemy_hitbox.h && Player_Y + 40 > Alien_Y;

        if(Collision)
        {
            return true;
        }
    }
    return false;
}

void Enemy::Enemy_Formation_Movement()
{
    static Uint32 Last_Move = 0;
    const Uint32 Move_Delay = 1000;

    Uint32 Current_Time = SDL_GetTicks();

    if(Current_Time - Last_Move < Move_Delay)
    {
        return ;
    }

    Last_Move = Current_Time;

    Formation_X += 8 * Direction; // Move Horizontally

    int Rightmost_X = -1; // two variables to track the extreme horizontal positions
    int Leftmost_X = 800;

    for(Enemy &Alien : Enemies)
    {
        if(!Alien.Is_Alive())
        {
            continue;
        }
        if(Alien.Original_Pos_X > Rightmost_X)
        {
            Rightmost_X = Alien.Original_Pos_X;
        }
        if(Alien.Original_Pos_X < Leftmost_X)
        {
            Leftmost_X = Alien.Original_Pos_X;
        }
    }

    int Right_Edge = Rightmost_X + Formation_X + Enemies.front().get_Enemy_Width();// front() returns the frist element in a vector
    int Left_Edge = Leftmost_X + Formation_X;

    int Next_Right_Edge = Right_Edge + (8 * Direction); // where the edges would be after another movement step
    int Next_Left_Edge = Left_Edge + (8 * Direction);

    //Check Screen Boundaries
    if(Direction == 1 && Next_Right_Edge >= 800)
    {
        Direction *= -1; // Reverse the Direction
        Formation_Y += 16; // Move the Formation down 16 pixels
    }
    if(Direction == -1 && Next_Left_Edge <= 0)
    {
        Direction *= -1; 
        Formation_Y += 16;
    }
    
    Formation_X += 8 * Direction;
}

void Enemy::UFO_Render()
{
    SDL_Rect UFO_Desitnation =
    {
        get_Object_PositionX(),
        get_Object_PositionY(),
        Enemy_hitbox.w,
        Enemy_hitbox.h
    };

    SDL_RenderCopy(renderer, Enemy_Texture, nullptr, &UFO_Desitnation);
}

void Enemy::Enemy_Ufo(SDL_Renderer *renderer)
{
    
    Uint32 Current_Time = SDL_GetTicks();


    if(UFO_Texture == nullptr)
    {
        UFO_Texture = IMG_LoadTexture(renderer, "Enemy_UFO.png");

        if(UFO_Texture == nullptr)
        {
            cout << "Failed to load UFO Texture" << SDL_GetError() << endl;
            return;
        }
    }
    
    if(UFO == nullptr && Formation_Y >= 20)
    {
        if(Next_Spawn_Time == 0)
        {
            Next_Spawn_Time = Current_Time + 3000 + rand() % 5000;
        }

        if(Current_Time >= Next_Spawn_Time)
        {
            UFO = new Enemy(renderer, UFO_Texture, 1, 0, 0, 65, 100);
        }
    }

    if(UFO != nullptr)
    {
        UFO->Update_Position();
        UFO->UFO_Render();

        if(UFO->get_Object_PositionX() > 800)
        {
         delete UFO;
         UFO = nullptr;

         Next_Spawn_Time = Current_Time + 5000 + rand() % 10000;
        }
    }
}

void Enemy::Enemy_Ufo_Cleanup()
{
    if(UFO != nullptr)
    {
        delete UFO;
        UFO = nullptr;
    }

    if(UFO_Texture != nullptr)
    {
        SDL_DestroyTexture(UFO_Texture);
    }

    Next_Spawn_Time = 0;
}

void Enemy::Enemy_Ufo_Reset()
{
    if(UFO != nullptr)
    {
        delete UFO;
        UFO = nullptr;
    }

    if(UFO_Texture != nullptr)
    {
        SDL_DestroyTexture(UFO_Texture);
        UFO_Texture = nullptr;
    }

    Next_Spawn_Time = 0;
}

bool Enemy::UFO_Check_Hit(int X, int Y, int W, int H)
{
    if(UFO == nullptr)
    {
        return false;
    }

    SDL_Rect Projectile = {X, Y, W, H};

    SDL_Rect UFO_Rect = 
    {
        UFO->get_Object_PositionX(),
        UFO->get_Object_PositionY(),
        UFO->Enemy_hitbox.w,
        UFO->Enemy_hitbox.h
    };

    if(SDL_HasIntersection(&Projectile, &UFO_Rect))
    {
        delete UFO;
        UFO = nullptr;

        Current_Score += 150;

        Next_Spawn_Time = SDL_GetTicks() + 5000;

        return true;
    }

    return false;
}

void Enemy::Enemy_Reset()
{
    for(Enemy &Alien : Enemies)
    {
        Alien.Enemy_Alive = true;
    }

    Current_Alien = 0;

    Formation_X = 0;
    Formation_Y = 0;
    Direction = 1;

    Current_Score = 0;

    Last_Alien_Time = SDL_GetTicks();
}