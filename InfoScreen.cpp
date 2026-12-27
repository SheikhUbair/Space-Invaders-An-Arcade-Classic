#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "InfoScreen.h"
using namespace std;

InfoScreen::InfoScreen(SDL_Renderer *renderer, TTF_Font *font, SDL_Color textColor)
{
    this->renderer = renderer; // Left hand renderer is class member while the Right hand renderer is the Constructor parameter
    this->font = font;
    this->textColor = textColor;

    // const char* means a pointer to the characters that should not be modified through that pointer.
    const char *Alien_Files[Total_Aliens] = // Array containing Four image filenames
    {
        "Enemy_UFO.png",
        "Enemy_Alien_30.png",
        "Enemy_Alien_20.png",
        "Enemy_Alien_10.png"
    };

    // Loads Each image and stores the resulting SDL texture pointer in the corresponding array position
    for(int i = 0 ; i < Total_Aliens; i++)
    {
        Alien_Texture [i] = IMG_LoadTexture(renderer, Alien_Files[i]); // IMG_LoadTexture loads image directly from the SDL texture.

        if(Alien_Texture[i] == nullptr) // If loading fails, SDL returns nullptr
        {
            cout << "Failed to load : " << IMG_GetError() << endl;
        }
    }
}

void InfoScreen::Info_Screen_Reset()
{
    Current_Line = 0;
    Letters = 0;
    Last_Time  = SDL_GetTicks(); // getticks tells us about the number of milliseconds it has been since SDL was initialized 
  
    for(int i = 0; i < Total_Lines; i++)
    {
        if(Info_Screen_Texture[i] != nullptr) // If the InfoSCreeNTexture still points to some texture
        {
            SDL_DestroyTexture(Info_Screen_Texture[i]); // Destroy that texture
            Info_Screen_Texture[i] = nullptr; // Put the cureent pointer of InfoScreenTexture[] to nullptr.
        }

        Info_Line_Width[i] = 0;
        Info_Line_Height[i] = 0;
    }
}

void InfoScreen::Info_Screen_Update()
{
    if(Current_Line >= Total_Lines) // if the last line is reached then the function exits
    {
        return;
    }

    if(SDL_GetTicks() - Last_Time >= Typing_Speed) // Checks typing delay
    {
        if(Letters < Info_Screen_Message[Current_Line].length()) // If the full length of the current String has not been reached
        {
            Letters++; // Increment letters
            Last_Time = SDL_GetTicks(); // Last time is updated

            // Destroys the Previous Texture
         if(Info_Screen_Texture[Current_Line] != nullptr) // a pointer that holds the address of a destroyed texture can be dangerous
         {
            SDL_DestroyTexture(Info_Screen_Texture[Current_Line]);
            Info_Screen_Texture[Current_Line] = nullptr;
         }

         string Visible_Text = Info_Screen_Message[Current_Line].substr(0, Letters);
         // temperory string 
         // Stores the characters that should be visible right now like P then PL then PLA
         // substr creates a new string conatining the selected portion

         // Create Surface of the substr
         SDL_Surface *Info_Screen_Surface = TTF_RenderText_Solid(font, Visible_Text.c_str(), textColor);
        
         if(Info_Screen_Surface != nullptr) // If the pointer InfoSCreenSurface is not pointing to a nullptr
         {
            Info_Screen_Texture[Current_Line] = SDL_CreateTextureFromSurface(renderer, Info_Screen_Surface); // Draw the Current Text from the Surface

            Info_Line_Width[Current_Line] = Info_Screen_Surface->w; // Line width is set to the Surface width
            Info_Line_Height[Current_Line] = Info_Screen_Surface->h; // Line Height is set to the Surface height

            SDL_FreeSurface(Info_Screen_Surface); // Free the Surface 
         }
        }
        // Used to Switch From one String to another
        else if(Current_Line < Total_Lines - 1)
        {
         Current_Line++;
         Letters = 0;
         Last_Time = SDL_GetTicks();
        }
    } 
}

void InfoScreen::Info_Screen_Render()
{
    for(int i = 0; i < 2; i++) // Rendering first 2 header lines
    {
        if(Info_Screen_Texture[i] != nullptr)
        {
            SDL_Rect Info_Screen_Rect = 
            {
                400 - Info_Line_Width[i] / 2,
                210 + i * 40,
                Info_Line_Width[i],
                Info_Line_Height[i]
            };

            SDL_RenderCopy(renderer, Info_Screen_Texture[i], nullptr, &Info_Screen_Rect);
        }
    }

    if(Current_Line >= 2) // Rendering Alien images
    {
        for(int i = 0; i < Total_Aliens; i++)
        {
            SDL_Rect Alien_Rect = 
            {
                300,
                295 + i * 50,
                40,
                40
            };

            if(Alien_Texture[i] != nullptr)
            {
                SDL_RenderCopy(renderer, Alien_Texture[i], nullptr, &Alien_Rect);
            }
        }
    }

    for(int i = 2 ; i < Total_Lines ; i++) // Render rest of the String array
    {
        if(Info_Screen_Texture[i] != nullptr)
        {
            int row = i - 2;

            SDL_Rect Points_Rect = 
            {
                360,
                310 + row * 50,
                Info_Line_Width[i],
                Info_Line_Height[i]
            };

            SDL_RenderCopy(renderer, Info_Screen_Texture[i], nullptr, &Points_Rect);
        }
    }
}

bool InfoScreen::IsFinished() const
{
    // First Condition checks if all the final line has been reached and the 2nd condition checks if every character in that final line has been revealed
    return Current_Line == Total_Lines - 1 && Letters >= Info_Screen_Message[Current_Line].length();
}

void InfoScreen::Info_Screen_Cleanup()
{
    for(int i = 0; i < Total_Lines ; i++) // loop through all 6 textures of the String and destroy them
    {
        if(Info_Screen_Texture[i] != nullptr)
        {
            SDL_DestroyTexture(Info_Screen_Texture[i]);
            Info_Screen_Texture[i] = nullptr;
        }
    }

    for(int i=0 ; i < Total_Aliens; i++) // loop through all 4 textures of the Aliens and destroy them
    {
        if(Alien_Texture[i] != nullptr)
        {
            SDL_DestroyTexture(Alien_Texture[i]);
            Alien_Texture[i] = nullptr;
        }
    }
}