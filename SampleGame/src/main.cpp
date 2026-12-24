/**
 * @file main.cpp
 * @brief Provides the program entry point.
 */

#include "Application.h"
#include "SampleGame.h"

/**
 * @brief Creates the game and application, then runs the application.
 * @return Zero after the window closes.
 */
int main()
{
    SampleGame game;
    Application application(game);
    return application.run();
}
