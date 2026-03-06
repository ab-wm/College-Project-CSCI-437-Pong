#ifndef PONGBALL_H
#define PONGBALL_H
#include "vectorData.hpp"

// Class that takes care of the pong ball. Takes care of calculations of reflections
class PongBall {
private:
    double ballThickness = 0; //Values must be initialized by caller
    double baseVelocity = 0;
    double baseAcceleration = 0;
    double worldWidth = 0;
    double worldHeight = 0;
    const double RANDOMNESS = 1; //The max randomness
public:
    Vector2D ballVector; //Vector2D for finer management of ball vector.

    PongBall(); //=default

    // Setters
    void setWorldSize(const double & width, const double & height); //Set the size of the world within which the ball exists
    void setBallThickness(const double & thickness);
    void setBallVelocityAndAcceleration(const double & velocity, const double & acceleration);

    // Modifiers
    void resetBallToCenter(); //Reset ball to the center of the screen and resets acceleration and velocity direction
    void topWallReflection(); //Change velocity and acceleration vector if there is a reflection from the top wall
    void bottomWallReflection(); //Change velocity and acceleration vector if there is a reflection from the bottom wall
    void paddleReflection(); //Change velocity and acceleration vector is there is a reflection from a paddle
    void moveBall(); //Update stored position with stored vector data
};
#endif //PONGBALL_H
