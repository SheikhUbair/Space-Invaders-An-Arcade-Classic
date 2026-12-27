#ifndef INFOSCREEN_H
#define INFOSCREEN_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <string>
using namespace std;

class InfoScreen
{
 private:
  static const int Total_Lines = 6;
  static const int Total_Aliens = 4;

  SDL_Renderer *renderer;
  TTF_Font *font;
  SDL_Color textColor;

  //Array of Strings
  
  string Info_Screen_Message[Total_Lines] = // Source string
  {
    "PLAYER 1 START",
    "** SCORE TABLE **",
    "= ? POINTS",
    "= 30 POINTS",
    "= 20 POINTS",
    "= 10 POINTS"
  };

  int Current_Line = 0; // which string from the array we will be displaying i.e 0 to 5
  int Letters = 0; // how many characters of that string to show

  Uint32 Last_Time = 0; // when was the time the last character for the string appeared
  const Uint32 Typing_Speed = 50; // millisconds between each character
  // uint32 means unsigned 32 bit integer datatype.

  SDL_Texture *Info_Screen_Texture[Total_Lines] = {}; // this stores a separate  texture for each line of the string array.

  int Info_Line_Width[Total_Lines] = {};
  int Info_Line_Height[Total_Lines] = {};

  SDL_Texture *Alien_Texture[Total_Aliens] = {};

 public:
  InfoScreen(SDL_Renderer *renderer, TTF_Font *font, SDL_Color textColor);

  void Info_Screen_Reset();
  void Info_Screen_Update();
  void Info_Screen_Render();
  void Info_Screen_Cleanup();

  bool IsFinished() const;

};

#endif