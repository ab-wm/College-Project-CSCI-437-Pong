//Using SDL and standard IO
#include <SDL.h>
#include <iostream>
#include <pongRenderer.hpp>
#include "pongLogic.hpp"

void errorMsg(const std::string& msg)
{
  std::cerr << msg << " (" << SDL_GetError() << ")" << std::endl;
  exit(0);
}

static void gameView(PongRenderer& renderGame, PongLogic& logic, bool& running, bool& showGame, bool& showMenu, SDL_Event& e);
static void titleView(PongRenderer& renderGame, PongLogic& logic, bool& running, bool& showGame, bool& showMenu, SDL_Event& e);


int main(int argv, char** args)
{
  /*** Initialization ***/
  //Game components
  PongRenderer renderGame; //Renderer
  PongLogic logic("NORMAL");

  // Initialize SDL
  if( SDL_Init( SDL_INIT_VIDEO ) < 0 ) errorMsg("SDL could not initialize!");

  // Initialize renderer
  renderGame.updateRender();
  renderGame.setPaddleRect(logic.getPongPaddle(1), 1);
  renderGame.setPaddleRect(logic.getPongPaddle(2), 2);

  /*** Main Loop ***/
  bool running = true;
  bool showTitle = true; // Flags for tracking which screen is shown
  bool showGame = false;

  SDL_Event e;

  // While application is running
  while( running )
  {
    // Render the correct screen
    if (showTitle)
      titleView(renderGame, logic, running, showGame, showTitle, e);
    if (showGame)
      gameView(renderGame, logic, running, showGame, showTitle, e);
  }

  /*** Clean Up ***/
  // Clean up will occur through the destructor of PongRenderer once it goes out of scope

  // Quit SDL subsystems
  SDL_Quit();
  
  // Done.
  return 0;
}

// For coordinating the game view (i.e, the actual game of pong)
static void gameView(PongRenderer& renderGame, PongLogic& logic, bool& running, bool& showGame, bool& showMenu, SDL_Event& e) {
  static bool gameComplete = false; // Track the progress

  while( SDL_PollEvent( &e ) != 0 )
  {
    // Check resize
    if (e.window.event == SDL_WINDOWEVENT_RESIZED) {
      renderGame.updateScreenSize();
    }
    // When the end of game is reached
    if (gameComplete) {
      if (e.type == SDL_KEYDOWN) {
        if (e.key.keysym.sym == SDLK_r) { // Reset the game with the same difficulty
          // Reset Logic with same difficulty
          logic.resetLogic(logic.getDifficulty());
          // Reset renderer
          renderGame.resetRenderState();
          // Reset flag
          gameComplete = false;
        }
        else if (e.key.keysym.sym == SDLK_m) { // Show menu
          renderGame.setMenuStatus(true);
          renderGame.resetRenderState();
          showMenu = true;
          showGame = false;
        }
      }
    }

    // User requests quit
    if( e.type == SDL_QUIT ) running = false;

    //// Pausing, resuming, quitting
    // Pause game by choice or lost focus
    if (e.window.event == SDL_WINDOWEVENT_FOCUS_LOST || e.window.event == SDL_WINDOWEVENT_RESIZED || (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_p)) {
      renderGame.setPauseStatus(true);
      logic.getPauseStatus(true);
    }
    // Resume game
    if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_l) {
      renderGame.setPauseStatus(false);
      logic.getPauseStatus(false);
    }
    // Quit game
    if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_u) running = false;

    //// Paddle Controls
    // Paddles are not/no longer being moved
    if ( e.type == SDL_KEYUP && (e.key.keysym.sym == SDLK_w || e.key.keysym.sym == SDLK_s))
      logic.resetPaddleMovement(1);

    // Move paddles
    if( e.type == SDL_KEYDOWN )
    {
      if (e.key.keysym.sym == SDLK_w) logic.updatePaddleMovement(1,2);
      if (e.key.keysym.sym == SDLK_s) logic.updatePaddleMovement(1,1);
    }

  }
  // Update all required components
  logic.updateLogic(); // Tell logic to process data for the current frame
  if (logic.gameStatus() >= 1) gameComplete = true; // Update flags
  renderGame.setScore(logic.getPlayerScore(1), logic.getPlayerScore(2)); // Render score
  renderGame.setPaddleRect(logic.getPongPaddle(1), 1); // Give positions to renderer
  renderGame.setPaddleRect(logic.getPongPaddle(2), 2);
  renderGame.setBallRect(logic.getPongBall());
  renderGame.setGameStatus(logic.gameStatus()); // Set game state for renderer
  renderGame.updateRender(); // Tell renderer to process the next frame
}

// For coordinating the title screen
static void titleView(PongRenderer& renderGame, PongLogic& logic, bool& running, bool& showGame, bool& showMenu, SDL_Event& e) {

  // Lambda function for setting the game state of the difficulties
  auto setDifficulty = [&logic, &renderGame, &showGame, &showMenu] (const std::string& choice) {
    // Modify objects
    logic.resetLogic(choice);
    renderGame.setMenuStatus(false);
    renderGame.setPauseStatus(true); //To not jumpscare the player
    logic.getPauseStatus(true);
    // Set flags
    showGame = true;
    showMenu = false;
  };

  // Capture SDL events
  while (SDL_PollEvent(&e) != 0) {
    // User requests quit
    if (e.type == SDL_QUIT) running = false;

    // Check resize
    if (e.window.event == SDL_WINDOWEVENT_RESIZED) {
      renderGame.updateScreenSize();
    }

    if (e.type == SDL_KEYDOWN) {
      if (e.key.keysym.sym == SDLK_1) setDifficulty("EASY"); //User chooses easy
      if (e.key.keysym.sym == SDLK_2) setDifficulty("NORMAL"); //User chooses normal
      if (e.key.keysym.sym == SDLK_3) setDifficulty("HARD"); //User chooses hard
      if (e.key.keysym.sym == SDLK_4) running = false; //User requests to quit
    }
  }

  // Update all require components
  renderGame.updateRender();
}
