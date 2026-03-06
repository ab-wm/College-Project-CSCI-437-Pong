#include "pongBall.hpp"
#include <random>

PongBall::PongBall() // Must manually set world size and desired acceleration/velocity/thickness
=default;

    /****************************************************/
/*************************** SETTERS ***************************/
    /****************************************************/

// Sets the world size
void PongBall::setWorldSize(const double &width, const double &height) {
    worldWidth = width;
    worldHeight = height;
}
// Sets the ball thickness
void PongBall::setBallThickness(const double &thickness) {
    ballThickness = thickness;
}
// Sets ball velocity and acceleration.
void PongBall::setBallVelocityAndAcceleration(const double &velocity, const double &acceleration) {
    baseVelocity = velocity;
    baseAcceleration = acceleration;
}


     /****************************************************/
/*************************** MODIFIERS ***************************/
     /****************************************************/

// Resets the ball to the center of the screen, and starts ball with stored velocity and acceleration
void PongBall::resetBallToCenter() {

    // Set position
    ballVector.setPosition(worldWidth / 2 - ballThickness / 2, worldHeight / 2 - ballThickness / 2);

    // Set up randomness
    std::random_device rd; //https://www.codestudy.net/blog/why-is-the-use-of-rand-considered-bad/
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> signRand(1, 2);
    std::uniform_real_distribution<double> angleRand(0.0, 1.0);

    // Add some randomness to the angle
    double angle;
    int sign = signRand(gen); //Choose positive or negative
    if (sign == 2)
        sign = -1;
    const double random = RANDOMNESS * angleRand(gen) * sign; //Get randomness value

    // Store the desired angle
    if ( signRand(gen) == 1) // To the left
        angle = 4.712389 - random;
    else                 // To the right
        angle = 1.57079 + random;

    // Set the angle
    ballVector.setVelocity(baseVelocity, angle);
    ballVector.setAcceleration(baseAcceleration, angle);
}

// Handles calculation for reflections with the top wall
void PongBall::topWallReflection() {
    double velocityAngle = ballVector.getAngleVelocity();
    double accelerationAngle = ballVector.getAngleAcceleration();
    double velocityReflectionAngle = 0;
    double accelerationReflectionAngle = 0;

    // Set up randomness
    std::random_device rd; //https://www.codestudy.net/blog/why-is-the-use-of-rand-considered-bad/
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> signRand(1, 2);
    std::uniform_real_distribution<double> angleRand(0.0, 0.5);

    // Add some randomness to the reflection
    int sign = signRand(gen); //Choose positive or negative
    if (sign == 2)
        sign -= 1;
    const double random = RANDOMNESS * angleRand(gen) * sign; //Get randomness value

    // Adjusts angles for reflection. Correct for randomness too extreme.
    // If ball is moving to the left
    if (ballVector.getHorizontalVelocity() < 0) {
        // Calculate reflection angle
        velocityReflectionAngle = velocityAngle - 3.142;
        accelerationReflectionAngle = accelerationAngle - 3.142;
        // Store new angles with randomness
        velocityAngle = 3.142 - velocityReflectionAngle + random; // Randomness
        accelerationAngle = 3.142 - accelerationReflectionAngle + random;
        // Correct extreme reflections
        if (velocityAngle < 1.74533) velocityAngle = 1.74533;
        else if (velocityAngle > 3.31612) velocityAngle = 3.31612;
        if (accelerationAngle < 1.74533) accelerationAngle = 1.74533;
        else if (accelerationAngle > 3.31612) accelerationAngle = 3.31612;

    } else { // Ball is moving right
        // Calculate reflection angle
        velocityReflectionAngle = 6.283 - velocityAngle;
        accelerationReflectionAngle = 6.283 - accelerationAngle;
        // Store new angles with randomness
        velocityAngle = velocityReflectionAngle + random;
        accelerationAngle = accelerationReflectionAngle + random;
        // Correct extreme reflections
        if (velocityAngle < 0.17453) velocityAngle = 0.17453;
        else if (velocityAngle > 1.39623) velocityAngle = 1.39623;
        if (accelerationAngle < 0.17453) accelerationAngle = 0.17453;
        else if (accelerationAngle > 1.39623) accelerationAngle = 1.39623;
    }

    // Store the new values
    ballVector.setVelocity(ballVector.getTotalVelocity(), velocityAngle);
    ballVector.setAcceleration(ballVector.getTotalAcceleration(), accelerationAngle);
}

//Handles calculation for reflections with the bottom wall
void PongBall::bottomWallReflection() {
    double velocityAngle = ballVector.getAngleVelocity();
    double accelerationAngle = ballVector.getAngleAcceleration();
    double velocityReflectionAngle = 0;
    double accelerationReflectionAngle = 0;

    // Set up randomness
    std::random_device rd; //https://www.codestudy.net/blog/why-is-the-use-of-rand-considered-bad/
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> signRand(1, 2);
    std::uniform_real_distribution<double> angleRand(0.0, 0.5);

    // Add some randomness to the reflection
    int sign = signRand(gen); //Choose positive or negative
    if (sign)
        sign -= 1;
    const double random = RANDOMNESS * angleRand(gen) * sign; //Get randomness value

    // Adjusts angles for reflection.
    // If ball is moving to the left
    if (ballVector.getHorizontalVelocity() < 0) {
        // Calculate reflection angle
        velocityReflectionAngle = 3.124 - velocityAngle;
        accelerationReflectionAngle = 3.124 - accelerationAngle;
        // Store new angles with randomness
        velocityAngle = 3.142 + velocityReflectionAngle + random; // Randomness
        accelerationAngle = 3.142 + accelerationReflectionAngle + random;
        // Correct extreme reflections
        if (velocityAngle < 3.3161) velocityAngle = 3.3161;
        else if (velocityAngle > 4.53786) velocityAngle = 4.53786;
        if (accelerationAngle < 3.3161) accelerationAngle = 3.3161;
        else if (accelerationAngle > 4.53786) accelerationAngle = 4.53786;

    } else { // Ball is moving right
        // Calculate reflection angle
        velocityReflectionAngle = velocityAngle;
        accelerationReflectionAngle = accelerationAngle;
        // Store new angles with randomness
        velocityAngle = 6.283 - velocityReflectionAngle + random;
        accelerationAngle = 6.283 - accelerationReflectionAngle + random;
        // Correct extreme reflections
        if (velocityAngle < 4.8869) velocityAngle = 4.8869;
        else if (velocityAngle > 6.10865) velocityAngle = 6.10865;
        if (accelerationAngle < 4.8869) accelerationAngle = 4.8869;
        else if (accelerationAngle > 6.10865) accelerationAngle = 6.10865;
    }

    // Store the new values
    ballVector.setVelocity(ballVector.getTotalVelocity(), velocityAngle);
    ballVector.setAcceleration(ballVector.getTotalAcceleration(), accelerationAngle);
}

// Calculates the new velocity and angle of the ball after reflection
void PongBall::paddleReflection() {

    // Get current angle of velocity (Note: Acceleration angle is considered to be the same)
    const double velAng = ballVector.getAngleVelocity();

    // Calculate reflections depending on the paddle and direction of initial movement
    if ((velAng <= 1.571 && velAng >= 0) || (velAng >= 4.712 && velAng <= 6.283)) { // If it is the right paddle
        if (ballVector.getVerticalVelocity() < 0) {
            // Moving up
            ballVector.setVelocity(ballVector.getTotalVelocity(), 4.7124 - (ballVector.getAngleVelocity() - 4.7124));
            ballVector.setAcceleration(ballVector.getTotalAcceleration(), 4.7124 - (ballVector.getAngleAcceleration() - 4.7124));
        } else {
            // Moving down
            ballVector.setVelocity(ballVector.getTotalVelocity(), 1.5708 + (1.5708 - ballVector.getAngleVelocity()));
            ballVector.setAcceleration(ballVector.getTotalAcceleration(), 1.5708 + ( 1.5708 - ballVector.getAngleAcceleration()));
        }
    } else {
        // It is the left paddle
        if (ballVector.getVerticalVelocity() < 0) {
            //Moving up
            ballVector.setVelocity(ballVector.getTotalVelocity(), 4.7124 + (4.7124 - ballVector.getAngleVelocity()));
            ballVector.setAcceleration(ballVector.getTotalAcceleration(), 4.7124 + (4.7124 - ballVector.getAngleAcceleration()));
        } else {
            // Moving down
            ballVector.setVelocity(ballVector.getTotalVelocity(), 1.5708 - (ballVector.getAngleVelocity() - 1.5708));
            ballVector.setAcceleration(ballVector.getTotalAcceleration(), 1.5708 - (ballVector.getAngleAcceleration() - 1.5708));
        }
    }
}

// Updates the coordinates of the ball from the stored acceleration and velocity
void PongBall::moveBall() {
    ballVector.updatePos();
    // Bug fix, prevent ball from potentially escaping the play area.
    if (ballVector.getCoordinateY() < 0)
        ballVector.setPosition(ballVector.getCoordinateX(), 0);
    else if (ballVector.getCoordinateY() > worldHeight)
        ballVector.setPosition(ballVector.getCoordinateX(), worldHeight);

}


