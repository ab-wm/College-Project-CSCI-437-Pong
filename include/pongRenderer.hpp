#ifndef pongRenderer
#define pongRenderer

#include <SDL.h>
#include <iostream>
#include "pongRect.hpp"

// The main class that takes care of the rendering of the game. Control of events are coordinated by main (such as pausing or lost focus)
class PongRenderer {
    private:
        //Window size control
        int screenHeightDefault = 768;
        int screenWidthDefault = 1024;
        const int MIN_SCREEN_HEIGHT = 384;
        const int MIN_SCREEN_WIDTH = 512;

        //Score tracker to avoid repeated texture creation (has no bearing on the calculation of the score)
        struct {
            int playerOne = 0;
            int playerTwo = 0;
        } score;
        int scoreStatus = 0; //Tracks if the game has been won (1 = playerOne | 2 = playerTwo)

        //Rects
        PongRect paddleRectOne;
        PongRect paddleRectTwo;
        PongRect ballRect;

        //Textures and other components
        SDL_Texture* scoreTexture = nullptr;
        void createScoreTexture(); // Creates the score texture
        SDL_Texture* playerOneWinTexture = nullptr;
        SDL_Texture* playerTwoWinTexture = nullptr;
        SDL_Texture* pauseTexture = nullptr;
        SDL_Texture* titleTexture = nullptr;
        SDL_Texture* gameControlsTexture = nullptr;
        SDL_Texture* winControlsTexture = nullptr;
        SDL_Texture* menuSelectionTexture = nullptr;
        void createGeneralTextures(); // Creates the above textures (other than score and title)
        void createColorfulTitle(); //I just wanted to make a rainbow title screen
        //Game state flags
        bool gamePaused = false;
        bool gameTitle = true; // If menu needs to be shown

        //Window and renderer
        SDL_Window* pongWindow;
        SDL_Renderer* pongRender;

        //Error Handler
        static void errorMsg(const std::string& msg);

    public:
        //Constructor, Destructor and Core updaters
        PongRenderer();
        ~PongRenderer();

        void updateRender();
        void resetRenderState(); //Resets the data of the renderer

        //Screen related functions
        void updateScreenSize();

        //The distinct render states
        void drawGameArea(); //Draws the game itself
        void drawTitleScreen(); //Draws the title screen

        //Data setters
        void setGameStatus(const int & status); //Gets information from logic if any player has one
        void setScore(const int & p1, const int & p2); //Gets the score information and creates scoreSurface if valid
        void setPaddleRect(const PongRect &rect, const int & choice); //Gets the PongRect information for the paddles
        void setBallRect(const PongRect &rect); //Gets the BallRect information for the paddles;

        //State setters
        void setPauseStatus(const bool & status);
        void setMenuStatus(const bool & status);
};
#endif