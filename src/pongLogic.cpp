#include <random>
#include <ctime>
#include <iostream>
#include <memory>
#include "pongLogic.hpp"

//Error Handler. Will close program (dirtily)
void PongLogic::errorMsg (const std::string& msg){
    std::cerr << msg << std::endl;
    exit(0);
}

// Constructor. Set initial data and positions of objects
PongLogic::PongLogic(const std::string & choice)
{
    // Storing difficulty
    if (choice != "EASY" && choice != "NORMAL" && choice != "HARD")
        errorMsg("Error: PongLogic::PongLogic() : Invalid difficulty choice");
    difficulty = choice;

    // Setup collider
    collision.setPlayAreaWidth(WORLD_WIDTH);
    collision.setPlayAreaHeight(WORLD_HEIGHT);

    // Sets default data for objects
    paddleOne.setWorldSize(WORLD_WIDTH, WORLD_HEIGHT); //One
    paddleOne.setPaddleWidthLocation(WORLD_WIDTH/15);
    paddleTwo.setWorldSize(WORLD_WIDTH, WORLD_HEIGHT); //Two
    paddleTwo.setPaddleWidthLocation(WORLD_WIDTH*14/15);
    ball.setWorldSize(WORLD_WIDTH, WORLD_HEIGHT); //Ball
    ball.setBallThickness(BALL_THICKNESS);

    // Sets up the objects with the required values
    updateDifficulty(choice);

    // Sets the object positions to their defaults
    paddleOne.resetPaddleToCenter();
    paddleTwo.resetPaddleToCenter();
    ball.resetBallToCenter();
}



    /***********************************************************/
/**************************** CORE LOGIC ****************************/
   /***********************************************************/

// Resets the state of the logic object (other than difficulty)
void PongLogic::resetLogic(const std::string & diff) {
    //Resets scores
    score.playerOne = 0;
    score.playerTwo = 0;
    // Updates difficulty information. Input checking done by updateDifficulty()
    updateDifficulty(diff);
    //Resets positions of objects
    paddleOne.resetPaddleToCenter();
    paddleTwo.resetPaddleToCenter();
    ball.resetBallToCenter();
    //Reset flags
    gameComplete = false;
}

// Core logic Updater
// AI
// Collisions: Wall and paddle, wall and ball, ball and wall, ball with win boundaries
// Positions: Updates positions of the ball, Updates position of the paddle
void PongLogic::updateLogic() {
    //Avoid calculations if the game is complete or paused
    if (gameComplete || gamePaused)
        return;

    // Update AI on present location of paddle and ball. Move paddle according to request
    pongAI.getBallData(PongRect::rectCreator(ball.ballVector.getCoordinateX(), ball.ballVector.getCoordinateY(), BALL_THICKNESS, BALL_THICKNESS));
    pongAI.getPaddleData(PongRect::rectCreator(paddleTwo.paddleVector.getCoordinateX(), paddleTwo.paddleVector.getCoordinateY(), PADDLE_THICKNESS, paddleTwo.getPaddleSize()));
    updatePaddleMovement(2, pongAI.getPaddleInstruction());

    // Create rects representing future positions of the objects
    const PongRect futurePaddleOne = PongRect::rectCreator(paddleOne.paddleVector.getFutureCoordinateX(), paddleOne.paddleVector.getFutureCoordinateY(), PADDLE_THICKNESS, paddleOne.getPaddleSize());
    const PongRect futurePaddleTwo = PongRect::rectCreator(paddleTwo.paddleVector.getFutureCoordinateX(), paddleTwo.paddleVector.getFutureCoordinateY(), PADDLE_THICKNESS, paddleTwo.getPaddleSize());
    const PongRect futureBall = PongRect::rectCreator(ball.ballVector.getFutureCoordinateX(), ball.ballVector.getFutureCoordinateY(), BALL_THICKNESS, BALL_THICKNESS);

    /// Collisions

    // Paddle and wall
    if (collision.paddleWallCollision(futurePaddleOne)) paddleOne.wallCollisionReset();
    if (collision.paddleWallCollision(futurePaddleTwo)) paddleTwo.wallCollisionReset();

    // Paddle and ball
    // Give collision function the present position of the ball
    collision.getPresentPositionBall(PongRect::rectCreator(ball.ballVector.getCoordinateX(), ball.ballVector.getCoordinateY(), BALL_THICKNESS, BALL_THICKNESS));
    if (collision.paddleBallCollision(futurePaddleOne, futurePaddleTwo, futureBall))
        ball.paddleReflection();

    // Ball with walls
    if (collision.ballTopWallCollision(futureBall)) ball.topWallReflection();
    else if (collision.ballBottomWallCollision(futureBall)) ball.bottomWallReflection();

    // Ball with win boundaries
    if (collision.ballGoalCollision(futureBall)) {
        ball.resetBallToCenter();
        if (futureBall.x <= 0) score.playerTwo++;
        else score.playerOne++;
    }

    /// Update locations of objects
    // Update paddles
    paddleOne.movePaddle();
    paddleTwo.movePaddle();
    // Update ball
    ball.moveBall();

    // Check if score has been reached for future runs
    if (gameStatus() == 1 || gameStatus() == 2)
        gameComplete = true;
}

// To signal the end of the game. Used by both logic to avoid unnecessary computations and main() to control the game
// Returns the player number of the winner, if there are any
int PongLogic::gameStatus() const {
    if (score.playerOne >= TARGET_SCORE)
        return 1;
    if (score.playerTwo >= TARGET_SCORE)
        return 2;
    else
        return 0;
}

// Returns the difficulty of the game
std::string PongLogic::getDifficulty() const {
    return difficulty;
}

        /***********************************************************/
/**************************** UPDATERS AND MOVERS ****************************/
        /***********************************************************/

// Move Paddle
// direction == 1 : Down
// direction == 2 : Up
void PongLogic::updatePaddleMovement(const int &paddle, const int &direction) {
    // Get desired paddle
    PongPaddle* chosenPaddle = &paddleOne; //Initializing value to silence warnings of null
    if (paddle == 1) chosenPaddle = &paddleOne;
    else if (paddle == 2) chosenPaddle = &paddleTwo;
    else errorMsg("Error: PongRenderer::movePaddle() : Invalid argument");

    //Check direction input
    if (direction != 1 && direction != 2)
        errorMsg("Error: PongRenderer::movePaddle() : Invalid argument");

    // Check if the paddle is already moving in the desired direction, if not, reset velocity and acceleration and set new
    if ( (direction == 1 && chosenPaddle->paddleVector.getVerticalVelocity() <= 0 ) || ( direction == 2 && chosenPaddle->paddleVector.getVerticalVelocity() >= 0) ) {
        chosenPaddle->paddleVector.resetVelocity();
        chosenPaddle->paddleVector.resetAcceleration();
        if (direction == 1) {
            chosenPaddle->paddleVector.setVelocity(chosenPaddle->getPaddleDefaultSpeed(), 1.571);
            chosenPaddle->paddleVector.setAcceleration(chosenPaddle->getPaddleDefaultAcceleration(), 1.571);
        } else {
            chosenPaddle->paddleVector.setVelocity(chosenPaddle->getPaddleDefaultSpeed(), 4.712);
            chosenPaddle->paddleVector.setAcceleration(chosenPaddle->getPaddleDefaultAcceleration(), 4.712);
        }
    }
}

// Reset Paddle Movement. Intended for button inputs
void PongLogic::resetPaddleMovement(const int &paddle) {
    if (paddle == 1)
        paddleOne.stopPaddle();
    else if (paddle == 2)
        paddleTwo.stopPaddle();
    else
        errorMsg("Error: PongRenderer::resetPaddle() : Invalid argument");
}

// Updates the difficulty of the game
void PongLogic::updateDifficulty(const std::string & diff) {
    // Input check
    if (diff != "EASY" && diff != "NORMAL" && diff != "HARD")
        errorMsg("Error: PongLogic::PongLogic() : Invalid difficulty choice");

    // Store difficulty
    difficulty = diff;

    // Paddles
    //Player
    if (difficulty == "EASY") {
        paddleOne.setPaddleSize(easy.paddleSizePlayer); //Size
        paddleOne.setPaddleDefaultSpeed(easy.paddleSpeedPlayer); //Speed
        paddleOne.setPaddleDefaultAcceleration(easy.paddleAccelerationPlayer); //Acceleration
    }
    else if (difficulty == "NORMAL") {
        paddleOne.setPaddleSize(normal.paddleSizePlayer); //Size
        paddleOne.setPaddleDefaultSpeed(normal.paddleSpeedPlayer); //Speed
        paddleOne.setPaddleDefaultAcceleration(normal.paddleAccelerationPlayer); //Acceleration
    }
    else {
        paddleOne.setPaddleSize(hard.paddleSizePlayer); //Size
        paddleOne.setPaddleDefaultSpeed(hard.paddleSpeedPlayer); //Speed
        paddleOne.setPaddleDefaultAcceleration(hard.paddleAccelerationPlayer); //Acceleration
    }

    //AI
    if (difficulty == "EASY") {
        paddleTwo.setPaddleSize(easy.paddleSizeAI); //Size
        paddleTwo.setPaddleDefaultSpeed(easy.paddleSpeedAI); //Speed
        paddleTwo.setPaddleDefaultAcceleration(easy.paddleAccelerationAI); //Acceleration
    }
    else if (difficulty == "NORMAL") {
        paddleTwo.setPaddleSize(normal.paddleSizeAI); //Size
        paddleTwo.setPaddleDefaultSpeed(normal.paddleSpeedAI); //Speed
        paddleTwo.setPaddleDefaultAcceleration(normal.paddleAccelerationAI); //Acceleration
    }
    else {
        paddleTwo.setPaddleSize(hard.paddleSizeAI); //Size
        paddleTwo.setPaddleDefaultSpeed(hard.paddleSpeedAI); //Speed
        paddleTwo.setPaddleDefaultAcceleration(hard.paddleAccelerationAI); //Acceleration
    }

    // Ball
    if (difficulty == "EASY") ball.setBallVelocityAndAcceleration(easy.ballSpeed, easy.ballAcceleration);
    else if (difficulty == "NORMAL") ball.setBallVelocityAndAcceleration(normal.ballSpeed, normal.ballAcceleration);
    else ball.setBallVelocityAndAcceleration(hard.ballSpeed, hard.ballAcceleration);
}

   /***********************************************************/
/**************************** GETTERS ****************************/
   /***********************************************************/

// Returns a PongRect representing the current location and size of the paddle
// choice == 1 : Player one
// choice == 2 : Player two
PongRect PongLogic::getPongPaddle(const int &choice) const
{
    switch (choice)
    {
    case 1:
        return PongRect::rectCreator(paddleOne.paddleVector.getCoordinateX(), paddleOne.paddleVector.getCoordinateY(), PADDLE_THICKNESS, paddleOne.getPaddleSize());
    case 2:
        return PongRect::rectCreator(paddleTwo.paddleVector.getCoordinateX(), paddleTwo.paddleVector.getCoordinateY(), PADDLE_THICKNESS, paddleTwo.getPaddleSize());
    default:
        std::cerr << "Error: PongRenderer::getPongPaddle() : Invalid argument" << std::endl;
        exit(0); //Hardcoded due to const attribute
    }
}

// Returns a PongRect representing the current location and size of the paddle
PongRect PongLogic::getPongBall() const {
    return PongRect::rectCreator(ball.ballVector.getCoordinateX(), ball.ballVector.getCoordinateY(), BALL_THICKNESS, BALL_THICKNESS);
}

// Finds out if the game is paused to prevent computations
void PongLogic::getPauseStatus(const bool & status) {
    gamePaused = status;
}

// Return score.
// choice == 1 : Player one
// choice == 2 : Player two
int PongLogic::getPlayerScore(const int &choice) const
{
    switch (choice)
    {
    case 1: return score.playerOne;
    case 2: return score.playerTwo;
    default: std::cerr << "Error: PongRenderer::getPlayerScore() : Invalid argument, returning player 1 value" << std::endl;
             return score.playerOne;
    }

}