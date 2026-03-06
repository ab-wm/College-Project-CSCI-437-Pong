#ifndef PONGLOGIC_H
#define PONGLOGIC_H
#include "pongPaddle.hpp"
#include "pongBall.hpp"
#include "pongRect.hpp"
#include "pongCollision.hpp"
#include "pongAI.hpp"

class PongLogic{
    private:
        //Data about difficulty
        const struct{
            const double ballSpeed = 0.005; //Ball
            const double ballAcceleration = 0.000005;
            const double paddleSizePlayer = 0.20; //Player
            const double paddleSpeedPlayer = 0.001;
            const double paddleAccelerationPlayer = 0.0005;
            const double paddleSizeAI = 0.15; //AI
            const double paddleSpeedAI = 0.001;
            const double paddleAccelerationAI = 0.00009;
        } easy;
        const struct {
            const double ballSpeed = 0.007; //Ball
            const double ballAcceleration = 0.000009;
            const double paddleSizePlayer = 0.20; //Player
            const double paddleSpeedPlayer = 0.001;
            const double paddleAccelerationPlayer = 0.0005;
            const double paddleSizeAI = 0.175; //AI
            const double paddleSpeedAI = 0.001;
            const double paddleAccelerationAI = 0.00025;
        } normal;
        const struct {
            const double ballSpeed = 0.0085; //Ball
            const double ballAcceleration = 0.00001;
            const double paddleSizePlayer = 0.20; //Player
            const double paddleSpeedPlayer = 0.001;
            const double paddleAccelerationPlayer = 0.0005;
            const double paddleSizeAI = 0.20; //AI
            const double paddleSpeedAI = 0.001;
            const double paddleAccelerationAI = 0.0007;
        } hard;
        std::string difficulty; //Tracks chosen difficulty for other functions

        //Score struct
        struct{
            int playerOne = 0;
            int playerTwo = 0;
        } score;

        //Game objects
        PongPaddle paddleOne; //Paddle for player one
        PongPaddle paddleTwo; //Paddle for player two
        PongBall ball; //Ball of the game

        //AI
        PongAI pongAI;

        //World coordinates and other constants
        const double WORLD_HEIGHT = 1;
        const double WORLD_WIDTH = 1;
        const double PADDLE_THICKNESS = 0.0075;
        const double BALL_THICKNESS = 0.010;
        const int TARGET_SCORE = 11;

        //Game state trackers
        bool gamePaused = false;
        bool gameComplete = false; //Prevents additional calculations if this is set after game score is reaches

        //Collision helper
        PongCollision collision;

        //Simple function for the management of errors that should end the program
        static void errorMsg (const std::string& msg);

    public:
        explicit PongLogic(const std::string & choice); //Constructor

        //Core logic
        void updateLogic(); //Updates all the components
        int gameStatus() const; // Returns 1 or 2 to signal the player that has won
        std::string getDifficulty() const; // Returns difficulty
        void resetLogic(const std::string & diff); //Reset the state of the game

        //Updaters and Movers
        void updatePaddleMovement(const int &paddle, const int &direction); //Chooses paddle's movement direction
        void resetPaddleMovement(const int& paddle); //Resets paddle movement
        void updateDifficulty(const std::string & diff); //Update the difficulty of the game

        //Getters
        PongRect getPongPaddle(const int & choice) const; //Get Paddle rects
        PongRect getPongBall() const; //Get ball rect
        void getPauseStatus(const bool& status); //Find out if the game is paused. Sets flag accordingly
        int getPlayerScore(const int & choice) const; //Returns current score of the chosen player
};
#endif