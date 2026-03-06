#ifndef PONGCOLLISION_HPP
#define PONGCOLLISION_HPP
#include "pongRect.hpp"

// Class to check for collisions between objects, the data of which are supplied from the outside
class PongCollision {
    private:
        double playAreaWidth = 1; //Default values
        double playAreaHeight= 1;
        PongRect presentRectBall; // Tracks the past position of the ball
    public:
        //Setters
        void setPlayAreaWidth(const double &width);
        void setPlayAreaHeight(const double &height);
        //Getters
        void getPresentPositionBall(const PongRect &rect);

        //Collision Functions
        //Paddles
        bool paddleWallCollision(const PongRect & rect) const ;
        //Ball
        bool ballTopWallCollision(const PongRect & rect) ;
        bool ballBottomWallCollision(const PongRect & rect) const ;
        bool ballGoalCollision(const PongRect & rect) const ;
        //Both
        bool paddleBallCollision(const PongRect & paddleRectOne, const PongRect & paddleRectTwo, const PongRect & ballRect) const;
};
#endif