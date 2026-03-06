#ifndef PONGPADDLE_H
#define PONGPADDLE_H
#include "vectorData.hpp"

// Class to manage the pong paddles. Takes care of collision calculation with the wall.
class PongPaddle{
    private:
        //Values must be initialized by the caller
        double paddleSize = 0;
        double worldWidth = 0;
        double worldHeight = 0;
        double paddleDefaultSpeed = 0; // Not used for any calculations, just stored
        double paddleDefaultAcceleration = 0;

    public:
        Vector2D paddleVector; //Vector2D for finer management of paddle vector

        PongPaddle();

        // Setters
        void setWorldSize(const double & width, const double & height); //Set the size of the world within which the paddle exists
        void setPaddleSize(const double & size); //Size
        void setPaddleWidthLocation(const double & width); //Set the location where the paddle with exist in the game
        void setPaddleDefaultSpeed(const double & speed); //Speed
        void setPaddleDefaultAcceleration(const double & acceleration); //Acceleration

        // Modifiers
        void resetPaddleToCenter(); //Reset the paddle to the middle of the screen
        void wallCollisionReset(); //Remove all velocity components if the paddle hits the wall
        void movePaddle(); //Update stored position with stored vector data
        void stopPaddle(); //Stop the paddle if input stops

        // Getters
        double getPaddleSize() const;
        double getPaddleDefaultSpeed() const;
        double getPaddleDefaultAcceleration() const;

};
#endif