#include <SDL.h>
#include <iostream>
#include <string>
#include <cstdio>
#include <SDL2_gfxPrimitives.h>
#include <SDL_ttf.h>
#include "pongRenderer.hpp"
#include "SDL_image.h"

//Error handler
void PongRenderer::errorMsg (const std::string& msg){
    std::cerr << msg << " (" << SDL_GetError() << ")" << std::endl;
    exit(0);
}

        /****************************************************/
/*************************** TEXTURE CREATORS ***************************/
        /****************************************************/

// Creates score texture
void PongRenderer::createScoreTexture(){
    // Turn on TTF
    if( TTF_Init() < 0 )
        errorMsg("Unable to initialize TTF!");

    //Open font
    TTF_Font* textFont = TTF_OpenFont("../resource/Arial.ttf", 500);
    if (textFont == nullptr)
        errorMsg("Font could not be initialized!");

    //Create surface
    const std::string textString = std::to_string(score.playerOne) + " : " + std::to_string(score.playerTwo);
    constexpr SDL_Color textColor = {0,0,0};
    SDL_Surface *scoreSurface = TTF_RenderText_Solid(textFont, textString.c_str(), textColor);
    if (scoreSurface == nullptr)
        errorMsg("Surface could not be initialized");

    //Create texture and store for future use
    scoreTexture = SDL_CreateTextureFromSurface(pongRender, scoreSurface);
    if (scoreTexture == nullptr)
        errorMsg("Texture could not be created");

    //Close font and free surface
    TTF_CloseFont(textFont);
    SDL_FreeSurface(scoreSurface);
}

// Creates textures for the playerOne and playerTwo win textures, as well as the pauseTexture, title screen textures
void PongRenderer::createGeneralTextures() {
    // Turn on TTF
    if( TTF_Init() < 0 )
        errorMsg("Unable to initialize TTF!");

    //Open font
    TTF_Font* textFont = TTF_OpenFont("../resource/Arial.ttf", 18);
    if (textFont == nullptr)
        errorMsg("Font could not be initialized!");

    // Create desired strings
    const std::string playerOneString = "Player One Wins!!!";
    const std::string playerTwoString = "Player Two Wins!!!";
    const std::string pauseString = "Game is Paused";

    //Create surfaces
    constexpr SDL_Color textColor = {0,0,0};
    SDL_Surface *playerOneSurface = TTF_RenderText_Solid(textFont, playerOneString.c_str(), textColor);
    SDL_Surface *playerTwoSurface = TTF_RenderText_Solid(textFont, playerTwoString.c_str(), textColor);
    SDL_Surface *pauseSurface = TTF_RenderText_Solid(textFont, pauseString.c_str(), textColor);
    if (playerOneSurface == nullptr || playerTwoSurface == nullptr || pauseSurface == nullptr)
        errorMsg("Surface could not be initialized");

    //Create textures and store for future use
    playerOneWinTexture = SDL_CreateTextureFromSurface(pongRender, playerOneSurface);
    playerTwoWinTexture = SDL_CreateTextureFromSurface(pongRender, playerTwoSurface);
    pauseTexture = SDL_CreateTextureFromSurface(pongRender, pauseSurface);
    gameControlsTexture = IMG_LoadTexture(pongRender, "../resource/controls.png");
    winControlsTexture = IMG_LoadTexture(pongRender, "../resource/winControls.png");
    menuSelectionTexture = IMG_LoadTexture(pongRender, "../resource/menuSelection.png");

    if (playerOneWinTexture == nullptr || playerTwoWinTexture == nullptr || pauseTexture == nullptr || gameControlsTexture == nullptr || winControlsTexture == nullptr || menuSelectionTexture == nullptr)
        errorMsg("Texture could not be created");

    //Close font and free surfaces
    TTF_CloseFont(textFont);
    SDL_FreeSurface(playerOneSurface);
    SDL_FreeSurface(playerTwoSurface);
    SDL_FreeSurface(pauseSurface);
}

// Create a title that changes colors. (Compute intensive due to repeated texture creation)
void PongRenderer::createColorfulTitle() {
    //Static variables that track current rgb color
    static uint8_t rColor = 255;
    static uint8_t gColor = 0;
    static uint8_t bColor = 0;

    //Update the rgb value
    static bool firstRed = false;
    static bool firstGreen = false;
    static bool firstBlue = false;
    if (gColor >= 255 || firstGreen) {
        if (rColor <= 0 || firstRed) {
            if (bColor >= 255 || firstBlue) {
                if (gColor <= 0) {
                    if (rColor >= 255) {
                        if (bColor <= 0) {
                            // Restart
                            firstRed = false;
                            firstGreen = false;
                            firstBlue = false;
                            gColor++;
                        }
                        else {bColor--;}
                    }
                    else {rColor++;}
                }
                else {firstBlue = true; gColor--;}
            }
            else {firstRed = true; bColor++;}
        }
        else {firstGreen = true; rColor--;}
    }
    else gColor++;

    //Turn on TTF
    if ( TTF_Init() < 0 )
        errorMsg("Unable to initialize TTF!");

    //Open font
    TTF_Font* textFont = TTF_OpenFont("../resource/Arial.ttf", 50);
    if (textFont == nullptr)
        errorMsg("Font could not be initialized!");

    //Create desired string
    const std::string titleString = "Pong!";

    //Create surface
    const SDL_Color textColor = {rColor, gColor, bColor};
    SDL_Surface *titleSurface = TTF_RenderText_Solid(textFont, titleString.c_str(), textColor);
    if (titleSurface == nullptr)
        errorMsg("Surface could not be initialized");

    //Create texture
    titleTexture = SDL_CreateTextureFromSurface(pongRender, titleSurface);

    if (titleTexture == nullptr)
        errorMsg("Texture could not be created");

    //Close font and free surfaces
    TTF_CloseFont(textFont);
    SDL_FreeSurface(titleSurface);
}


         /****************************************************/
/********************* CONSTRUCTOR AND DESTRUCTOR *********************/
         /****************************************************/

// Constructor
PongRenderer::PongRenderer() {
    //Create window
    pongWindow = SDL_CreateWindow( "Pong!!!", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, screenWidthDefault, screenHeightDefault, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if ( pongWindow == nullptr )
        errorMsg("Window could not be created!");

    SDL_Delay(100);

    //Create renderer
    pongRender = SDL_CreateRenderer( pongWindow, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if ( pongRender == nullptr)
        errorMsg("Renderer could not be initialized!");
    
    //Initialize textures
    createScoreTexture();
    createGeneralTextures();
}

// Destructor
PongRenderer::~PongRenderer(){
    // Destroy textures
    SDL_DestroyTexture(scoreTexture);
    SDL_DestroyTexture(playerOneWinTexture);
    SDL_DestroyTexture(playerTwoWinTexture);
    SDL_DestroyTexture(pauseTexture);
    SDL_DestroyTexture(titleTexture);
    SDL_DestroyTexture(gameControlsTexture);
    SDL_DestroyTexture(winControlsTexture);
    SDL_DestroyTexture(menuSelectionTexture);

    // Destroy everything else
    SDL_DestroyRenderer(pongRender);
    SDL_DestroyWindow(pongWindow);
}


      /****************************************************/
/********************* CORE AND WINDOW UPDATERS *********************/
      /****************************************************/

// Core logic of renderer. Coordinates all events that should happen on each render of the frame
void PongRenderer::updateRender() {
    //Select what to be shown, based on stored flag
    if (gameTitle)
        drawTitleScreen();
    else
        drawGameArea();

    //Render to screen
    SDL_RenderPresent(pongRender);
}

// Resets the renderers state, such as resetting the score and flags
void PongRenderer::resetRenderState() {
    //Reset score and create new texture
    score.playerOne = 0;
    score.playerTwo = 0;
    createScoreTexture();

    //Reset score flag
    scoreStatus = 0;
}

// The main game
void PongRenderer::drawGameArea() {
    //Game areas
    const SDL_Rect menuBar{0,0,screenWidthDefault,screenHeightDefault/8};
    const SDL_Rect playArea{0,screenHeightDefault/8,screenWidthDefault,static_cast<int>(static_cast<float>(screenHeightDefault)*7/8)};

    //Menu Bar
    SDL_RenderSetViewport(pongRender, &menuBar);
    SDL_SetRenderDrawColor(pongRender, 88, 92, 92, SDL_ALPHA_OPAQUE);
    SDL_RenderFillRect(pongRender, nullptr);

    //Add scoreTemp texture and display in the middle
    const SDL_Rect scrRect = {menuBar.w/2-menuBar.w/12, menuBar.h/4, menuBar.w/6, menuBar.h/2};
    SDL_RenderCopy(pongRender, scoreTexture, nullptr, &scrRect);
    //Create rects for the game status in the top right, and show desired status
    const SDL_Rect statusRect = {static_cast<int>(menuBar.w - menuBar.w/3.15), static_cast<int>(menuBar.h/3.55), menuBar.w/4, static_cast<int>(menuBar.h/2.5)};
    if (scoreStatus == 1)
        SDL_RenderCopy(pongRender, playerOneWinTexture, nullptr, &statusRect);
    else if (scoreStatus == 2)
        SDL_RenderCopy(pongRender, playerTwoWinTexture, nullptr, &statusRect);
    else if (gamePaused)
        SDL_RenderCopy(pongRender, pauseTexture, nullptr, &statusRect);

    //Create rect to show controls and related control information on the top left
    const SDL_Rect controlsRect = {menuBar.w/80, menuBar.h/12, static_cast<int>(menuBar.w*2/5.1), menuBar.h*14/16};
    if (scoreStatus == 0) //Normal game
        SDL_RenderCopy(pongRender, gameControlsTexture, nullptr, &controlsRect);
    else //Game has been won
        SDL_RenderCopy(pongRender, winControlsTexture, nullptr, &controlsRect);


    ///Game area
    SDL_RenderSetViewport(pongRender, &playArea);
    SDL_SetRenderDrawColor(pongRender, 0, 0, 0, SDL_ALPHA_OPAQUE);
    SDL_RenderFillRect(pongRender, nullptr);

    //Adjust size of rects to fit the viewport of playArea
    paddleRectOne.h *= playArea.h; paddleRectOne.w *= playArea.w; //Paddle Rect One
    paddleRectOne.x *= playArea.w; paddleRectOne.y *= playArea.h;
    paddleRectTwo.h *= playArea.h; paddleRectTwo.w *= playArea.w; //Paddle Rect One
    paddleRectTwo.x *= playArea.w; paddleRectTwo.y *= playArea.h;
    ballRect.h *= playArea.h; ballRect.w *= playArea.w; //Ball Rect
    ballRect.x *= playArea.w; ballRect.y *= playArea.h;

    //Create SDL_Rects for paddles
    const SDL_Rect paddleSDLOne{static_cast<int>(paddleRectOne.x), static_cast<int>(paddleRectOne.y), static_cast<int>(paddleRectOne.w), static_cast<int>(paddleRectOne.h)};
    const SDL_Rect paddleSDLTwo{static_cast<int>(paddleRectTwo.x), static_cast<int>(paddleRectTwo.y), static_cast<int>(paddleRectTwo.w), static_cast<int>(paddleRectTwo.h)};
    //Create circle primitive for ball
    filledCircleRGBA(pongRender, static_cast<short>(ballRect.x), static_cast<short>(ballRect.y), static_cast<short>(ballRect.w/2), 255, 255, 255, SDL_ALPHA_OPAQUE);
    //Show the rects
    SDL_SetRenderDrawColor(pongRender, 255, 255, 255, SDL_ALPHA_OPAQUE);
    SDL_RenderFillRect(pongRender, &paddleSDLOne);
    SDL_RenderFillRect(pongRender, &paddleSDLTwo);
}

// The title screen
void PongRenderer::drawTitleScreen() {
    //Menu area
    const SDL_Rect backGround {0, 0, screenWidthDefault, screenHeightDefault};
    const SDL_Rect titleRect {static_cast<int>(screenWidthDefault/2 - screenWidthDefault/2.5), screenHeightDefault/9, screenWidthDefault*8/10, screenHeightDefault/3};
    const SDL_Rect titleTextRect {titleRect.w/8, titleRect.h/16, titleRect.w*6/8, titleRect.h*7/8};
    const SDL_Rect menuRect {screenWidthDefault/2 - screenWidthDefault/3, static_cast<int>(screenHeightDefault/2.2), static_cast<int>(screenWidthDefault/1.53), static_cast<int>(screenHeightDefault/2.1)};
    const SDL_Rect menuSelectionRect{0, 0, menuRect.w, menuRect.h};

    //Render background first
    SDL_RenderSetViewport(pongRender, &backGround);
    SDL_SetRenderDrawColor(pongRender, 0, 0, 0, SDL_ALPHA_OPAQUE);
    SDL_RenderFillRect(pongRender, nullptr);

    //Render title area
    SDL_RenderSetViewport(pongRender, &titleRect);
    createColorfulTitle(); //Create updated texture
    SDL_RenderCopy(pongRender, titleTexture, nullptr, &titleTextRect); //Copy text to the inner titleTextRect

    //Render the selection area
    SDL_RenderSetViewport(pongRender, &menuRect);
    SDL_RenderCopy(pongRender, menuSelectionTexture, nullptr, &menuSelectionRect);
}

// If the window is resized, give new values
void PongRenderer::updateScreenSize(){
    // Get present window size
    int presentWidth;
    int presentHeight;
    SDL_GetRendererOutputSize(pongRender, &presentWidth, &presentHeight);

    // Adjust for extreme resizes
    if (presentWidth <= MIN_SCREEN_WIDTH)
        screenWidthDefault = MIN_SCREEN_WIDTH;
    else
        screenWidthDefault = presentWidth;
    if ( presentHeight <= MIN_SCREEN_HEIGHT)
        screenHeightDefault = MIN_SCREEN_HEIGHT;
    else
        screenHeightDefault = presentHeight;

    SDL_SetWindowSize(pongWindow, screenWidthDefault, screenHeightDefault);
}

     /****************************************************/
/*************************** SETTERS ***************************/
     /****************************************************/

// Gets the status of the game (win or not, as well as which one)
// Stores 0 if game is not complete, 1 if player 1 has won and 2 if player 2 has won
void PongRenderer::setGameStatus(const int & status)
{ scoreStatus = status; }

// Function to update score information, and create texture if necessary
void PongRenderer::setScore(const int & p1, const int & p2){
    //Only create texture if the score has changed
    if (score.playerOne != p1 || score.playerTwo != p2){
        score.playerOne = p1;
        score.playerTwo = p2;
        createScoreTexture();
    }
}

// Gets the shape information of the paddle, according to choice
void PongRenderer::setPaddleRect(const PongRect &rect, const int & choice)
{
    if (choice == 1)
        paddleRectOne = rect;
    else if (choice == 2)
        paddleRectTwo = rect;
    else
        std::cerr << "Error: PongRenderer::setPaddleRect() : Invalid argument" << std::endl;
}

// Gets the shape information of the ball
void PongRenderer::setBallRect(const PongRect &rect)
{ ballRect = rect; }

// Gets the pause status of the game, and sets the appropriate flag
void PongRenderer::setPauseStatus(const bool &status)
{ gamePaused = status; }

// Gets the menu status of the game, and sets the appropriate flag
void PongRenderer::setMenuStatus(const bool &status)
{ gameTitle = status; }
