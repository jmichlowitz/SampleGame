/**
 * @file main.cpp
 * @brief Provides the program entry point.
 */

#include "Application.h"
#include "TriangleGame.h"

/**
 * @brief Creates the game and application, then runs the application.
 * @return Zero after the window closes.
 */
int main()
{
    TriangleGame game;
    Application application(game);
    return application.run();
}
