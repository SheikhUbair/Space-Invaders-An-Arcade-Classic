#include <iostream>
using namespace std;

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>

class Game_Object
{
   protected: // Encapsulation
   
   int Object_VelocityX;
   int Object_VelocityY;

   int Object_PositionX;
   int Object_PositionY;

   public:

   Game_Object(int VX, int VY, int PX, int PY)
   {
      Object_VelocityX = VX;
      Object_VelocityY = VY;

      Object_PositionX = PX;
      Object_PositionY = PY;
   }

   int get_Object_PositionX()
   {
      return Object_PositionX;
   }

   int get_Object_PositionY()
   {
      return Object_PositionY;
   }

   void set_Object_VeclocityX(int VX)
   {
      Object_VelocityX = VX;
   }

   int get_Object_VelocityX()
   {
      return Object_VelocityX;
   }

   void Update_Position()
   {
      Object_PositionX += Object_VelocityX;
   }

};

class Player : public Game_Object // Inheritance
{
   public:

   Player(int VX, int VY, int PX, int PY) : Game_Object (VX, VY, PX, PY)
   {
   }
};

class Enemey : public Game_Object
{
   public:

   Enemey(int VX, int VY, int PX, int PY) : Game_Object (VX, VY, PX, PY)
   {
   }
};

class Projectile : public Game_Object
{
   public:

   Projectile(int VX, int VY, int PX, int PY) : Game_Object (VX, VY, PX, PY)
   {
   }
};

int main(int argc, char *argv[])
{
   if(SDL_Init(SDL_INIT_VIDEO)!=0)
   {
    cout << "SDL Video Initilization Failed !\n" << endl;
   }

   if(TTF_Init() == -1) // initilize font
   {
    cout << "TTF Initilization failed !\n" << TTF_GetError() << endl;
    SDL_Quit();
    return 1;
   }

   if(IMG_Init(IMG_INIT_PNG) == 0)
   {
      cout << "SDL_Image Initilization Failed" << IMG_GetError() << endl;
      SDL_Quit();
      return 1;
   }

   SDL_Window *window = SDL_CreateWindow
   (
    "Space-Inavders An Arcade Classic",//Screen Title
    SDL_WINDOWPOS_CENTERED,// X position
    SDL_WINDOWPOS_CENTERED,// Y position
    800,// width of screen 
    600,// height of screen
    0// no special option
   );

   if(window ==NULL)
   {
    cout << "Window Could not be created !\n" << endl;
    SDL_Quit();
    return 1;
   }

   SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC); // Renderer for window, use best possible driver, use GPU for rendering work.

   if(renderer == NULL)
   {
    cout << "Renderer Could not be created : " << SDL_GetError() << endl;
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
   }

   TTF_Font *font = TTF_OpenFont("PressStart2P-Regular.ttf",17); // open font 

   SDL_Color white = {255, 255, 255, 255}; // color for font

   Player P1(0,0,335,520);

   bool running = true;

   int gamestate = 0; 
   int Menu_Selection = 0;
   int Pause_Menu_Selection = 0;

   SDL_Surface *Play_SurfaceA = TTF_RenderText_Solid(font, "1 PLAYER GAME A", white); // Game A means Normal Difficulty
   SDL_Surface *Play_SurfaceB = TTF_RenderText_Solid(font, "1 PLAYER GAME B", white); // Game B means Harder Difficulty
   SDL_Surface *Multiplayer_SurfaceA = TTF_RenderText_Solid(font, "2 PLAYER GAME A", white);
   SDL_Surface *Multiplayer_SurfaceB = TTF_RenderText_Solid(font, "2 PLAYER GAME B", white);
   SDL_Surface *Exit_Surface = TTF_RenderText_Solid(font, "LEAVE THE SPACE", white);
   SDL_Surface *Copyright_Surface = TTF_RenderText_Solid(font, "© SHEIKH UBAIR 2026-27", white);
   SDL_Surface *PersonalMessage_Surface = TTF_RenderText_Solid(font, "AHHHHHH! SHIT HERE WE GO AGAIN", white);
   SDL_Surface *Paused_Logo_Surface = TTF_RenderText_Solid(font, "GAME PAUSED", white);
   SDL_Surface *Paused_Menu_SurfaceA  = TTF_RenderText_Solid(font, "RESUME  THE BATTLE",white);
   SDL_Surface *Paused_Menu_SurfaceB = TTF_RenderText_Solid(font, "RESTART THE BATTLE",white);
   SDL_Surface *Paused_Menu_SurfaceC = TTF_RenderText_Solid(font, "VANISH FROM BATTLE", white);

   SDL_Texture *Play_TextureA = SDL_CreateTextureFromSurface(renderer, Play_SurfaceA);
   SDL_Texture *Play_TextureB = SDL_CreateTextureFromSurface(renderer, Play_SurfaceB);
   SDL_Texture *Multiplayer_TextureA = SDL_CreateTextureFromSurface(renderer, Multiplayer_SurfaceA);
   SDL_Texture *Multiplayer_TextureB = SDL_CreateTextureFromSurface(renderer, Multiplayer_SurfaceB);
   SDL_Texture *Exit_Texture = SDL_CreateTextureFromSurface(renderer, Exit_Surface);
   SDL_Texture *Copyright_Texture = SDL_CreateTextureFromSurface(renderer, Copyright_Surface);
   SDL_Texture *PersonalMessage_Texture = SDL_CreateTextureFromSurface(renderer, PersonalMessage_Surface);
   SDL_Texture *Selector_Texture = IMG_LoadTexture(renderer, "Alien.png");
   SDL_Texture *Logo_Texture = IMG_LoadTexture(renderer, "SpaceInvadersLogo.png");
   SDL_Texture *CJ_Texture = IMG_LoadTexture(renderer, "CJ.png");
   SDL_Texture *SpaceShip_Texture = IMG_LoadTexture(renderer, "Spaceship.png");
   SDL_Texture *Paused_Logo_Texture = SDL_CreateTextureFromSurface(renderer, Paused_Logo_Surface); 
   SDL_Texture *Paused_Menu_TextureA = SDL_CreateTextureFromSurface(renderer, Paused_Menu_SurfaceA);
   SDL_Texture *Paused_Menu_TextureB = SDL_CreateTextureFromSurface(renderer, Paused_Menu_SurfaceB);
   SDL_Texture *Paused_Menu_TextureC = SDL_CreateTextureFromSurface(renderer, Paused_Menu_SurfaceC);


   SDL_Rect Play_RectA = 
   {
    Play_RectA.x = 275,
    Play_RectA.y = 220,
    Play_RectA.w = Play_SurfaceA->w,
    Play_RectA.h = Play_SurfaceA->h
   };

   SDL_Rect Play_RectB = 
   {
      Play_RectB.x = 275,
      Play_RectB.y = 260,
      Play_RectB.w = Play_SurfaceB->w,
      Play_RectB.h = Play_SurfaceB->h
   };

   SDL_Rect Multiplayer_RectA = 
   {
    Multiplayer_RectA.x = 275,
    Multiplayer_RectA.y = 300,
    Multiplayer_RectA.w = Multiplayer_SurfaceA->w,
    Multiplayer_RectA.h = Multiplayer_SurfaceA->h
   };

   SDL_Rect Multiplayer_RectB =
   {
      Multiplayer_RectB.x = 275,
      Multiplayer_RectB.y = 340,
      Multiplayer_RectB.w = Multiplayer_SurfaceB->w,
      Multiplayer_RectB.h = Multiplayer_SurfaceB->h
   };

   SDL_Rect Exit_Rect =
   {
    Exit_Rect.x = 275,
    Exit_Rect.y = 380,
    Exit_Rect.w = Exit_Surface->w,
    Exit_Rect.h = Exit_Surface->h
   };

   SDL_Rect Copyright_Rect =
   {
      Copyright_Rect.x = 240,
      Copyright_Rect.y = 480,
      Copyright_Rect.w = Copyright_Surface->w,
      Copyright_Rect.h = Copyright_Surface->h
   };

   SDL_Rect PersonalMessage_Rect =
   {
      PersonalMessage_Rect.x = 170,
      PersonalMessage_Rect.y = 510,
      PersonalMessage_Rect.w = PersonalMessage_Surface->w,
      PersonalMessage_Rect.h = PersonalMessage_Surface->h
   };

   SDL_Rect Selector_Rect = 
   {
      Selector_Rect.x = 210,
      Selector_Rect.y = 220,
      Selector_Rect.w = 30,
      Selector_Rect.h = 25
   };

   SDL_Rect Logo_Rect =
   {
      Logo_Rect.x = 150,
      Logo_Rect.y = 50,
      Logo_Rect.w = 500,
      Logo_Rect.h = 150
   };

   SDL_Rect CJ_Rect =
   {
      CJ_Rect.x = 700,
      CJ_Rect.y = 495,
      CJ_Rect.w = 40,
      CJ_Rect.h = 40
   };


   SDL_Rect SpaceShip_Rect = 
   {
      SpaceShip_Rect.x = P1.get_Object_PositionX(),
      SpaceShip_Rect.y = P1.get_Object_PositionY(),
      SpaceShip_Rect.w = 40,
      SpaceShip_Rect.h = 40
   };

   SDL_Rect Paused_Logo_Rect = 
   {
      Paused_Logo_Rect.x = 210,
      Paused_Logo_Rect.y = 50,
      Paused_Logo_Rect.w = 400,
      Paused_Logo_Rect.h = 120
   };

   SDL_Rect Paused_Menu_RectA = 
   {
      Paused_Menu_RectA.x = 265,
      Paused_Menu_RectA.y = 240,
      Paused_Menu_RectA.w = Paused_Menu_SurfaceA->w,
      Paused_Menu_RectA.h = Paused_Menu_SurfaceA->h

   };

   SDL_Rect Paused_Menu_RectB = 
   {
      Paused_Menu_RectB.x = 265,
      Paused_Menu_RectB.y = 280,
      Paused_Menu_RectB.w = Paused_Menu_SurfaceB->w,
      Paused_Menu_RectB.h = Paused_Menu_SurfaceB->h
   };

   SDL_Rect Paused_Menu_RectC = 
   {
      Paused_Menu_RectC.x = 265,
      Paused_Menu_RectC.y = 320,
      Paused_Menu_RectC.w = Paused_Menu_SurfaceC->w,
      Paused_Menu_RectC.h = Paused_Menu_SurfaceC->h
   };

   SDL_FreeSurface(Play_SurfaceA);
   SDL_FreeSurface(Play_SurfaceB);
   SDL_FreeSurface(Multiplayer_SurfaceA);
   SDL_FreeSurface(Multiplayer_SurfaceB);
   SDL_FreeSurface(Exit_Surface);
   SDL_FreeSurface(Copyright_Surface);
   SDL_FreeSurface(PersonalMessage_Surface);
   SDL_FreeSurface(Paused_Logo_Surface);
   SDL_FreeSurface(Paused_Menu_SurfaceA);
   SDL_FreeSurface(Paused_Menu_SurfaceB);
   SDL_FreeSurface(Paused_Menu_SurfaceC);


   SDL_Event event;

   while(running)
   {
      SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
      SDL_RenderClear(renderer);

      while(SDL_PollEvent(&event))
      {
         if(event.type == SDL_KEYDOWN)
         {
            if(Menu_Selection == 0 && gamestate == 0 && event.key.keysym.sym == SDLK_DOWN) // Alien is on Play text
            {
               Menu_Selection = 1; // Menu state change
               Selector_Rect.y= Play_RectB.y; // Y coordinate of Alien equal Y coordinate of Multiplayer text.
            }
            else if(Menu_Selection == 1 && gamestate == 0 && event.key.keysym.sym == SDLK_DOWN)
            {
               Menu_Selection = 2;
               Selector_Rect.y = Multiplayer_RectA.y;
            }
            else if(Menu_Selection == 2 && gamestate == 0 && event.key.keysym.sym == SDLK_DOWN)
            {
               Menu_Selection = 3;
               Selector_Rect.y = Multiplayer_RectB.y;
            }
            else if(Menu_Selection == 3 && gamestate == 0 && event.key.keysym.sym == SDLK_DOWN)
            {
               Menu_Selection = 4;
               Selector_Rect.y = Exit_Rect.y;
            }
            else if(Menu_Selection == 4 && gamestate == 0 && event.key.keysym.sym == SDLK_DOWN)
            {
               Menu_Selection = 0;
               Selector_Rect.y = Play_RectA.y;
            }
            else if(Menu_Selection == 4 && gamestate == 0 && event.key.keysym.sym == SDLK_UP)
            {
               Menu_Selection = 3;
               Selector_Rect.y = Multiplayer_RectB.y;
            }
            else if(Menu_Selection == 3 && gamestate == 0 && event.key.keysym.sym == SDLK_UP)
            {
               Menu_Selection = 2;
               Selector_Rect.y = Multiplayer_RectA.y;
            }
            else if(Menu_Selection == 2 && gamestate == 0 && event.key.keysym.sym == SDLK_UP)
            {
               Menu_Selection = 1;
               Selector_Rect.y = Play_RectB.y;
            }
            else if(Menu_Selection == 1 && gamestate == 0 && event.key.keysym.sym == SDLK_UP)
            {
               Menu_Selection = 0;
               Selector_Rect.y = Play_RectA.y;
            }
            else if(Menu_Selection == 0 && gamestate == 0 && event.key.keysym.sym == SDLK_UP)
            {
               Menu_Selection = 4;
               Selector_Rect.y = Exit_Rect.y;
            }
            else if(Menu_Selection == 4 && gamestate == 0 && event.key.keysym.sym == SDLK_RETURN) // Exit Game
            {
               Menu_Selection = 0;
               running = false;
            }
            else if(Menu_Selection == 0 && gamestate == 0 && event.key.keysym.sym == SDLK_RETURN) // Switch to Gameplay
            {
               gamestate = 1;
            }
            else if(gamestate ==1 && event.key.keysym.sym == SDLK_BACKSPACE) // Switch to Pause Screen
            {
               gamestate = 2;
               Selector_Rect.y = Paused_Menu_RectA.y;
            }
            else if(Pause_Menu_Selection == 0 && gamestate == 2 && event.key.keysym.sym == SDLK_DOWN)
            {
               Pause_Menu_Selection = 1;
               Selector_Rect.y = Paused_Menu_RectB.y;
            }
            else if(Pause_Menu_Selection == 1 && gamestate == 2 && event.key.keysym.sym == SDLK_DOWN)
            {
               Pause_Menu_Selection = 2;
               Selector_Rect.y = Paused_Menu_RectC.y;
            }
            else if(Pause_Menu_Selection == 2 && gamestate == 2 && event.key.keysym.sym == SDLK_DOWN)
            {
               Pause_Menu_Selection = 0;
               Selector_Rect.y = Paused_Menu_RectA.y;
            }
            else if(Pause_Menu_Selection == 2 && gamestate == 2 && event.key.keysym.sym == SDLK_UP)
            {
               Pause_Menu_Selection = 1;
               Selector_Rect.y = Paused_Menu_RectB.y;
            }
            else if(Pause_Menu_Selection == 1 && gamestate == 2 && event.key.keysym.sym == SDLK_UP)
            {
               Pause_Menu_Selection = 0;
               Selector_Rect.y = Paused_Menu_RectA.y;               
            }
            else if(Pause_Menu_Selection == 0 && gamestate == 2 && event.key.keysym.sym == SDLK_UP)
            {
               Pause_Menu_Selection = 2;
               Selector_Rect.y = Paused_Menu_RectC.y;
            }
            else if(Pause_Menu_Selection == 0 && gamestate == 2 && event.key.keysym.sym == SDLK_RETURN)
            {
               gamestate = 1;
            }
            else if(Pause_Menu_Selection == 2 && gamestate == 2 && event.key.keysym.sym == SDLK_RETURN) // Exit Game
            {
               Pause_Menu_Selection = 0;
               running = false;
            }
         }
      }
      
      if(gamestate == 1)
      {
      const Uint8 *keyboard = SDL_GetKeyboardState(NULL);

      if(keyboard[SDL_SCANCODE_A] && P1.get_Object_PositionX() >= 0)
      {
         P1.set_Object_VeclocityX(-1); 
      }
      else if(keyboard[SDL_SCANCODE_D] && P1.get_Object_PositionX() <= 760)
      {
         P1.set_Object_VeclocityX(+1);
      }
      else
      {
         P1.set_Object_VeclocityX(0);
      }

      P1.Update_Position();

      SpaceShip_Rect.x = P1.get_Object_PositionX();

      SDL_RenderCopy(renderer, SpaceShip_Texture, NULL, &SpaceShip_Rect);
      }

      if(gamestate == 0)
      {

         SDL_RenderCopy(renderer, Play_TextureA, NULL, &Play_RectA);
         SDL_RenderCopy(renderer, Play_TextureB, NULL, &Play_RectB);
         SDL_RenderCopy(renderer, Multiplayer_TextureA, NULL, &Multiplayer_RectA);
         SDL_RenderCopy(renderer, Multiplayer_TextureB, NULL, &Multiplayer_RectB);
         SDL_RenderCopy(renderer, Exit_Texture, NULL, &Exit_Rect);
         SDL_RenderCopy(renderer, Copyright_Texture, NULL, &Copyright_Rect);
         SDL_RenderCopy(renderer, PersonalMessage_Texture, NULL, &PersonalMessage_Rect);
         SDL_RenderCopy(renderer, Selector_Texture, NULL, &Selector_Rect);
         SDL_RenderCopy(renderer, Logo_Texture, NULL, &Logo_Rect);
         SDL_RenderCopy(renderer, CJ_Texture, NULL, &CJ_Rect);
      }
      if(gamestate == 2)
      {
        SDL_RenderCopy(renderer, Paused_Logo_Texture, NULL, &Paused_Logo_Rect);
        SDL_RenderCopy(renderer, Selector_Texture, NULL, &Selector_Rect);
        SDL_RenderCopy(renderer, Paused_Menu_TextureA, NULL, &Paused_Menu_RectA);
        SDL_RenderCopy(renderer, Paused_Menu_TextureB, NULL, &Paused_Menu_RectB);
        SDL_RenderCopy(renderer, Paused_Menu_TextureC, NULL, &Paused_Menu_RectC);
      }

      SDL_RenderPresent(renderer);
   }

   
   SDL_DestroyTexture(Play_TextureA);
   SDL_DestroyTexture(Play_TextureB);
   SDL_DestroyTexture(Multiplayer_TextureA);
   SDL_DestroyTexture(Multiplayer_TextureB);
   SDL_DestroyTexture(Exit_Texture);
   SDL_DestroyTexture(Copyright_Texture);
   SDL_DestroyTexture(PersonalMessage_Texture);
   SDL_DestroyTexture(Selector_Texture);
   SDL_DestroyTexture(Logo_Texture);
   SDL_DestroyTexture(CJ_Texture);
   SDL_DestroyTexture(SpaceShip_Texture);
   SDL_DestroyTexture(Paused_Logo_Texture);
   SDL_DestroyTexture(Paused_Menu_TextureA);
   SDL_DestroyTexture(Paused_Menu_TextureB);
   SDL_DestroyTexture(Paused_Menu_TextureC);

   SDL_DestroyRenderer(renderer);
   SDL_DestroyWindow(window);

   TTF_CloseFont(font);

   IMG_Quit();
   TTF_Quit();
   SDL_Quit();

   return 0;
}