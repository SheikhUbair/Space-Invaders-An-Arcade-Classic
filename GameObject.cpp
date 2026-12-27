#include "GameObject.h"

Game_Object::Game_Object(int VX, int VY, int PX, int PY)
{
    Object_VelocityX = VX;
    Object_VelocityY = VY;
    Object_PositionX = PX;
    Object_PositionY = PY;
};

void Game_Object::Set_Object_Position(int PX, int PY)
{
    Object_PositionX = PX;
    Object_PositionY = PY; 
}

int Game_Object::get_Object_PositionX()
{
    return Object_PositionX;
}

int Game_Object::get_Object_PositionY()
{
    return Object_PositionY;
}

void Game_Object::set_Object_VeclocityX(int VX)
{
    Object_VelocityX = VX;
}

int Game_Object::get_Object_VelocityX()
{
    return Object_VelocityX;
}

void Game_Object::Update_Position()
{
    Object_PositionX += Object_VelocityX;
    Object_PositionY += Object_VelocityY;
}