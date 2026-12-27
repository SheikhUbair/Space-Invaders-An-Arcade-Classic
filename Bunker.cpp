#include "Bunker.h"

std::vector<Bunker> Bunker::Bunkers;
//vector is a dynamic vector in c++ library
// <Bunker> specifies that this vector stores Bunker objects
// Bunker:: means this varibale stores BUnker objects
// Bunkers is the varibales name.
// THis vector is static which means each object has its own instance varibale.
// Each object would have its own position and block array.

Bunker::Bunker(int PX, int PY)
{
    Pos_X = PX; // stores the horizontal position of the bunker.
    Pos_Y = PY; // stores the vertical psoition of the bunker.

    const char *Shape[Rows] = 
    {
        "....XXXX....",
        "..XXXXXXXX..",
        ".XXXXXXXXXX.",
        "XXXXXXXXXXXX",
        "XXXXXXXXXXXX",
        "XXXX....XXXX",
        "XXXX....XXXX",
        "XXXX....XXXX",
    };

    for(int Row = 0 ; Row < Rows; Row++)
    {
        for(int Column = 0; Column < Columns; Column++)
        {
            Block[Row][Column] = (Shape[Row][Column] == 'X');
            // Here we are checking whether the character at current position is equal to X.
            // (Shape[Row][Column] == X) returns a boolean value true or false.
            // So if Block[0][0] = (Shape[0][0] == '.') then it returns false.
            // but if Block[0][4] = (Shape[0][4] == 'X') then it returns true.
        }
    }
}

void Bunker::Bunker_Render(SDL_Renderer *renderer)
{
    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);

    for(int Row = 0 ; Row < Rows; Row++)
    {
        for(int Column = 0; Column < Columns; Column++)
        {
            if(!Block[Row][Column]) // if Block[Row][Column] does not exist then continue i.e check the next block
            {
                continue;
            }

            // if block exits then calculate the blocks position and draw it.
            SDL_Rect Block_Rect = 
            {
                Pos_X + Column * Block_Width, // Calculate screen position of each individual block relative to its bunker
                Pos_Y + Row * Block_Height,
                Block_Width,
                Block_Height
            };

            SDL_RenderFillRect(renderer, &Block_Rect);
        }
    }
}

void Bunker::Bunker_Initialize(SDL_Renderer *renderer) // creating all four bunkers
{
    int Screen_Width,Screen_Height;

    SDL_GetRendererOutputSize(renderer, &Screen_Width, &Screen_Height);
    // this function retrieves the output dimensions of the renderer.
    // we want these values beacuse we want the bunkers relatigve to the screen dimensions
    // rather than hardcoding their positions.

    int Bunker_Y = Screen_Height - 150; // Bunkers vertical position.

    // Number of Bunkers on the screen are 4.
    
    for(int i = 1; i <= 4; i++) // Each iteration creates one bunker.
    {
        int Bunker_X = (Screen_Width * i / 5) - 30; // Bunkers horizontal position.
        // here we determine the position of the bunkers by dividing the screen in 5 horizontal parts.
        // and positioning the bunkers around the four section points.
        // -30 is an offset we use to adjust the position

        Bunkers.emplace_back(Bunker_X, Bunker_Y);
        // this is a function provided by std::vector.
        // it constructs a new element directly at the end of the vector
        //
    }
}

void Bunker::Bunker_Render_All(SDL_Renderer *renderer) // rendering every bunker
{
    for(Bunker &Shield : Bunkers)
    // Bunker &Shield : Bunkers this means for every BUnker object inside the bunkers vector create a refernce named Shield to that object.
    // and if we put that in a for loop the program will go through those created objects.
    {
        Shield.Bunker_Render(renderer); // calling the rendering function for each bunker.
    }
}

void Bunker::Bunker_Destroy_All()
{
    Bunkers.clear();
    // clear is a function provided by std::vector
    // it removes or destroys all the elements from the vector.
    // doesnt necessarily release the vectors allocated memory.
}

bool Bunker::Bunker_Check_Hit(int Projectile_X, int Projectile_Y, int Projectile_Width, int Projectile_Height) // collision detection
{
    for(Bunker &Shield : Bunkers)
    {
        for(int Row = 0; Row < Rows; Row++)
        {
            for(int Column = 0; Column < Columns; Column++)
            {
                if(!Shield.Block[Row][Column]) // checks wether the block exits or not
                // we use Shield.Block Because we need to access the blocks of each Bunker
                {
                    continue;
                }

                int Block_X = Shield.Pos_X + Column * Shield.Block_Width;
                int Block_Y = Shield.Pos_Y + Row * Shield.Block_Height; // Position for blocks in each bunker. 

                // AABB(Axis Aligned Bounding Box) Collision detection is used which checks if two rectangular objects overlap each other.
                bool Collision = Projectile_X < Block_X + Shield.Block_Width && Projectile_X + Projectile_Width > Block_X && Projectile_Y < Block_Y + Shield.Block_Height && Projectile_Y + Projectile_Height > Block_Y;
                
                if(Collision) // checks whether the projectiles overlap.
                {
                    Shield.Block[Row][Column] = false; // destroys the block with which projectile collides
                    return true; //return true if collision is detected and a block has been destroyed.
                }
            }
        }
    }
    return false; // return false if no bunker block is hit
}

bool Bunker::Bunker_Check_Alien_Reach(int Alien_Bottom)
{
    for(const Bunker &Shield : Bunkers)
    {
        if(Alien_Bottom >= Shield.Pos_Y) // check wether the aliens bottom has reached the Bunkers Y coordinate
        {
            Bunker_Destroy_All(); // if Alien reaches Bunkers destroy all Bunkers
            return true;
        }
    }

    return false; // if alien hasnt reached the bunker return false.
}
