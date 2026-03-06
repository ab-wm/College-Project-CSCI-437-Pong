#ifndef PONGAI_H
#define PONGAI_H
#include "pongRect.hpp"

// Class handling the AI of the opponent
class PongAI {
private:
    PongRect paddleRect; // The assigned paddle's data
    PongRect ballRect; // The ball's data

public:

    void getPaddleData(const PongRect & rect);
    void getBallData(const PongRect & rect);
    int getPaddleInstruction() const; // Gives the movement instruction to the caller
};

#endif