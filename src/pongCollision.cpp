#include "pongCollision.hpp"

     /****************************************************/
/*************************** SETTERS ***************************/
     /****************************************************/

// Setters
void PongCollision::setPlayAreaWidth(const double &width) {
    playAreaWidth = width;
}
void PongCollision::setPlayAreaHeight(const double &height) {
    playAreaHeight = height;
}


    /****************************************************/
/*************************** GETTERS ***************************/
    /****************************************************/

void PongCollision::getPresentPositionBall(const PongRect &rect) {
    presentRectBall = rect;
}


     /****************************************************/
/*************************** COLLISION ***************************/
     /****************************************************/

// Collision check between wall and paddle
bool PongCollision::paddleWallCollision(const PongRect &rect) const {
    //If the y coordinate of the paddle is less than zero or greater than the play area
    if (rect.y <= 0 || rect.y + rect.h >= playAreaHeight)
        return true;
    else
        return false;
}

// Collision check between top wall and ball
// ReSharper disable once CppMemberFunctionMayBeStatic
bool PongCollision::ballTopWallCollision(const PongRect &rect) {
    if (rect.y <= 0)
        return true;
    else
        return false;
}

// Collision check between bottom wall and ball
bool PongCollision::ballBottomWallCollision(const PongRect &rect) const {
    if (rect.y + rect.h >= playAreaHeight)
        return true;
    else
        return false;
}

// Collision check between goals and the wall (goals = left and right boundaries)
bool PongCollision::ballGoalCollision(const PongRect &rect) const {
    if (rect.x <= 0 || rect.x + rect.w >= playAreaWidth)
        return true;
    else
        return false;
}

// Collision check between paddles and the ball
bool PongCollision::paddleBallCollision(const PongRect & paddleRectOne, const PongRect & paddleRectTwo, const PongRect & ballRect) const {
    // Format
    // 1) Check if the future position goes past the paddle and the present is before
    // 2) Check if the y coordinates of the ball match with the paddle
    // Check collision with the first paddle (left)
    if ((paddleRectOne.x <= presentRectBall.x && paddleRectOne.x >= ballRect.x)
        && (paddleRectOne.y <= ballRect.y && paddleRectOne.y + paddleRectOne.h >= ballRect.y))
        return true;
    // Check collision with second paddle (right)
    else if ((paddleRectTwo.x >= presentRectBall.x + presentRectBall.w && paddleRectTwo.x < ballRect.x + ballRect.w)
             && (paddleRectTwo.y <= ballRect.y && paddleRectTwo.y + paddleRectTwo.h >= ballRect.y))
             return true;
    else
        return false;
}

