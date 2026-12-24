/**
 * @file TriangleGame.cpp
 * @brief Implements the TriangleGame class.
 */

#include "TriangleGame.h"

#include "Input.h"
#include "Renderer.h"

#include <algorithm>
#include <array>
#include <cmath>

namespace
{
/// Unrotated triangle vertices in normalized device coordinates.
constexpr std::array<sf::Vector2f, 3> triangleVertices{{
    {0.0F, 0.72F},
    {-0.68F, -0.55F},
    {0.68F, -0.55F},
}};

/// X coordinate of the triangle center, used as the rotation origin.
constexpr float triangleCenterX =
    (triangleVertices[0].x + triangleVertices[1].x + triangleVertices[2].x) / 3.0F;

/// Y coordinate of the triangle center, used as the rotation origin.
constexpr float triangleCenterY =
    (triangleVertices[0].y + triangleVertices[1].y + triangleVertices[2].y) / 3.0F;

/// Rotation speed in radians per second while an arrow key is held.
constexpr float rotationSpeed = 2.5F;

/// One full turn in radians.
constexpr float fullRotation = 6.28318530718F;

/// Horizontal size of the reference canvas used for scaling.
constexpr float referenceWidth = 960.0F;

/// Vertical size of the reference canvas used for scaling.
constexpr float referenceHeight = 540.0F;

/// Color used to clear the window before drawing.
const sf::Color backgroundColor(20, 26, 36);
}

/// @copydoc TriangleGame::TriangleGame()
TriangleGame::TriangleGame()
    : triangle_(sf::PrimitiveType::Triangles, triangleVertices.size())
{
    triangle_[0].color = sf::Color(250, 140, 64);
    triangle_[1].color = sf::Color(64, 184, 250);
    triangle_[2].color = sf::Color(140, 230, 115);
}

/// @copydoc IGame::handleInput()
void TriangleGame::handleInput(const Input& input)
{
    const bool leftPressed =
        input.isKeyPressed(sf::Keyboard::Key::Left);
    const bool rightPressed =
        input.isKeyPressed(sf::Keyboard::Key::Right);
    rotationDirection_ =
        static_cast<int>(leftPressed) - static_cast<int>(rightPressed);
}

/// @copydoc IGame::update()
void TriangleGame::update(float deltaSeconds)
{
    if (rotationDirection_ != 0) {
        rotationRadians_ = std::fmod(
            rotationRadians_ +
                static_cast<float>(rotationDirection_) * rotationSpeed * deltaSeconds,
            fullRotation);
        if (rotationRadians_ < 0.0F) {
            rotationRadians_ += fullRotation;
        }
    }
}

/// @copydoc IGame::render()
void TriangleGame::render(Renderer& renderer)
{
    const sf::Vector2u windowSize = renderer.getSize();
    const float width = static_cast<float>(windowSize.x);
    const float height = static_cast<float>(windowSize.y);
    const float scale = std::min(width / referenceWidth, height / referenceHeight);
    const float halfWidth = referenceWidth * 0.5F * scale;
    const float halfHeight = referenceHeight * 0.5F * scale;
    const float cosine = std::cos(rotationRadians_);
    const float sine = std::sin(rotationRadians_);

    for (std::size_t index = 0; index < triangleVertices.size(); ++index) {
        const float relativeX = triangleVertices[index].x - triangleCenterX;
        const float relativeY = triangleVertices[index].y - triangleCenterY;
        const float rotatedX = cosine * relativeX - sine * relativeY;
        const float rotatedY = sine * relativeX + cosine * relativeY;

        // Convert normalized device coordinates to SFML's pixel coordinates,
        // centering the triangle and preserving the reference aspect ratio.
        triangle_[index].position = {
            width * 0.5F + rotatedX * halfWidth,
            height * 0.5F - rotatedY * halfHeight,
        };
    }

    renderer.beginFrame(backgroundColor);
    renderer.draw(triangle_);
    renderer.endFrame();
}
