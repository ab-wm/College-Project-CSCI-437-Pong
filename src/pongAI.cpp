#include "../include/pongAI.hpp"


// Gets the data about the current position of the AI's paddle
void PongAI::getPaddleData(const PongRect &rect) {
    paddleRect = rect;
}

// Gets the data about the current position of the ball
void PongAI::getBallData(const PongRect &rect) {
    ballRect = rect;
}

// Processes the current information about the ball and paddle, and sends instruction
//    regarding the movement of the paddle
// return 1 - Move AI's paddle down
// return 2 - Move AI's paddle up
int PongAI::getPaddleInstruction() const {
    // Calculate the middle of the paddle and ball
    const double middleYCoordinatePadel = paddleRect.y + paddleRect.h/2;
    const double middleYCoordinateBall = ballRect.y + ballRect.h/2;

    // If the ball is above the center of the paddle, return 1
    if (middleYCoordinateBall >= middleYCoordinatePadel)
        return 1;
    else // Ball is below the center
        return 2;

}