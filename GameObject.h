#ifndef GAMEOBJECT_H // ifndef means if not defined . The Preprocessor checks whether GAMEOBJECT_h has alreadybeen defined.
#define GAMEOBJECT_H // This defines the macro GAMEOBJECT_H. if the header file is included again in the same compilation unit the preprocessor skips its content

class Game_Object
{
   protected: // Encapsulation
   
   int Object_VelocityX; // Horizontal Velocity of object
   int Object_VelocityY; // Vertical Velocity of the object
   int Object_PositionX; // Horizontal Position of the object on the Screen.
   int Object_PositionY; // Vertical Position of the Object on the Screen.

   public:

   Game_Object(int VX, int VY, int PX, int PY); // Constructor for the GameObject

   void Set_Object_Position(int PX, int PY); // Setter Function to set the Horizontal and Vertical Position of the Object.

   int get_Object_PositionX(); // Getter Funtion which returns the Horizontal Position of Object

   int get_Object_PositionY(); //  Getter Function which returns the Vertical Position of Object

   void set_Object_VeclocityX(int VX); // Setter Function to set the Horizontal Velocity of Object.

   int get_Object_VelocityX(); // Getter Function which returns the Vertical Veclocity of object
   
   void Update_Position(); // Funtion to Update the Positon of the object on the Screen.
};

#endif