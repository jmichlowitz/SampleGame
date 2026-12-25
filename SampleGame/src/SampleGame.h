/**
 * @file SampleGame.h
 * @brief Declares an interactive collision-algorithm visualizer.
 */

#pragma once

#include "Collision.h"
#include "IGame.h"

#include <array>

/**
 * @brief Displays and interactively tests the engine collision algorithms.
 *
 * The four panels cover rectangle/rectangle, circle/circle,
 * convex-polygon/convex-polygon, and circle/convex-polygon tests.
 */
class SampleGame : public IGame
{
public:
    /**
     * @brief Creates the visualizer with all test shapes at their defaults.
     */
    SampleGame() = default;

    /// @copydoc IGame::handleInput()
    void handleInput(const Input& input) override;

    /// @copydoc IGame::update()
    void update(float deltaSeconds) override;

    /// @copydoc IGame::render()
    void render(Renderer& renderer) override;

private:
    /// Translation for the movable B shape in each test panel.
    std::array<Vec2, 4> offsets_{};

    /// Panel whose B shape responds to movement input.
    std::size_t selectedTest_ = 0U;

    /// Direction held for the selected B shape.
    Vec2 movementDirection_{0.0F, 0.0F};
};
