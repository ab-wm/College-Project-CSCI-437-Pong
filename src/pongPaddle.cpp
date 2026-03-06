#include "pongPaddle.hpp"
#include <iostream>
#include "vectorData.hpp"

PongPaddle::PongPaddle()
= default; //Huh


     /****************************************************/
/*************************** SETTERS ***************************/
     /****************************************************/

// Set the world size of the paddle
void PongPaddle::setWorldSize(const double & width, const double & height)
{
    worldWidth = width;
    worldHeight = height;
}

// Set paddle size
void PongPaddle::setPaddleSize(const double & size)
{
    // If the size of the world is smaller than the set size, ignore request and print error
    if (size > worldHeight)
        std::cerr << "Error: pongPaddle::setPaddleSize() : Invalid size, ignoring request" << std::endl;
    else
        paddleSize = size;
}

// Set the horizontal position of the paddle within the world
void PongPaddle::setPaddleWidthLocation(const double & width)
{
    paddleVector.setPosition(width, paddleVector.getCoordinateY()); //Do not modify the currently stored y position
}

// Set paddle default speed
void PongPaddle::setPaddleDefaultSpeed(const double &speed) {
    paddleDefaultSpeed = speed;
}

// Set paddle default acceleration
void PongPaddle::setPaddleDefaultAcceleration(const double &acceleration) {
    paddleDefaultAcceleration = acceleration;
}


/****************************************************/
/*************************** MODIFIERS ***************************/
     /****************************************************/

// Reset paddle to the center of the screen
void PongPaddle::resetPaddleToCenter()
{
    paddleVector.resetAcceleration();
    paddleVector.resetVelocity();
    paddleVector.setPosition(paddleVector.getCoordinateX(), worldHeight/2.0 - paddleSize);
}

// Reset movement of the paddle and set coordinates to the appropriate edge
void PongPaddle::wallCollisionReset()
{
    //Find out which edge it would pass, and adjust y coordinate of the paddleVector
    if (paddleVector.getFutureCoordinateY() <= 0) // Top of screen
        paddleVector.setPosition(paddleVector.getCoordinateX(), 0);
    else // Bottom of screen
        paddleVector.setPosition(paddleVector.getCoordinateX(), worldHeight - paddleSize);
    paddleVector.resetAcceleration();
    paddleVector.resetVelocity();
}

// Move paddle according to stored vector data
void PongPaddle::movePaddle()
{ paddleVector.updatePos(); }

// Stop the paddle. Used for stopping the paddle from moving if the button is not being pressed
void PongPaddle::stopPaddle() {
    paddleVector.resetVelocity();
    paddleVector.resetAcceleration();
}

     /****************************************************/
/*************************** GETTERS ***************************/
     /****************************************************/

double PongPaddle::getPaddleSize() const {
    return paddleSize;
}

double PongPaddle::getPaddleDefaultSpeed() const {
    return paddleDefaultSpeed;
}

double PongPaddle::getPaddleDefaultAcceleration() const {
    return paddleDefaultAcceleration;
}



