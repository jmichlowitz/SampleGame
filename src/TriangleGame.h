/**
 * @file TriangleGame.h
 * @brief Declares the TriangleGame class that rotates and draws a triangle.
 */

#pragma once

#include "IGame.h"

#include <SFML/Graphics.hpp>

/**
 * @brief Game that draws a colored triangle rotated by the arrow keys.
 *
 * The left arrow key turns the triangle counter-clockwise. The right arrow
 * key turns it clockwise. Holding both keys stops rotation. Drawing keeps the
 * triangle centered and scales it in proportion to the window size.
 */
class TriangleGame : public IGame
{
public:
    /**
     * @brief Creates the triangle and sets its vertex colors.
     */
    TriangleGame();

    /// @copydoc IGame::handleInput()
    void handleInput(const Input& input) override;

    /// @copydoc IGame::update()
    void update(float deltaSeconds) override;

    /// @copydoc IGame::render()
    void render(Renderer& renderer) override;

private:
    /// Triangle vertices with fixed colors. Positions are set on each render.
    sf::VertexArray triangle_;

    /// Current rotation angle in radians, in the range [0, 2*pi).
    float rotationRadians_ = 0.0F;

    /// Rotation direction for the current frames: -1 right, 0 none, 1 left.
    int rotationDirection_ = 0;
};
