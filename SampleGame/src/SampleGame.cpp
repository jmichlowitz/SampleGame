/**
 * @file SampleGame.cpp
 * @brief Implements an interactive collision-algorithm visualizer.
 */

#include "SampleGame.h"

#include "Collision.h"
#include "Input.h"
#include "Renderer.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <sstream>
#include <string>

namespace
{
/// Reference width used for the visualizer's layout.
constexpr float referenceWidth = 960.0F;

/// Reference height used for the visualizer's layout.
constexpr float referenceHeight = 540.0F;

/// Movement speed for the selected test shape, in reference pixels per second.
constexpr float movementSpeed = 210.0F;

/// Maximum horizontal movement from the selected shape's starting position.
constexpr float maximumOffsetX = 105.0F;

/// Maximum vertical movement from the selected shape's starting position.
constexpr float maximumOffsetY = 34.0F;

/// Window background color.
const sf::Color backgroundColor(12, 18, 30);

/// Fill color for each test panel.
const sf::Color panelColor(22, 32, 49);

/// Border color for inactive test panels.
const sf::Color panelEdgeColor(66, 84, 110);

/// Border color for the selected test panel.
const sf::Color selectedEdgeColor(236, 190, 104);

/// Primary label color.
const sf::Color textColor(226, 234, 244);

/// Secondary label color.
const sf::Color mutedTextColor(143, 160, 181);

/// Fill color for shape A.
const sf::Color shapeAColor(83, 145, 210);

/// Outline color for shape A.
const sf::Color shapeAEdgeColor(157, 203, 242);

/// Fill color for a non-colliding shape B.
const sf::Color shapeSeparatedColor(194, 91, 96);

/// Outline color for a non-colliding shape B.
const sf::Color shapeSeparatedEdgeColor(246, 145, 145);

/// Fill color for a colliding shape B.
const sf::Color shapeCollidingColor(64, 166, 120);

/// Outline and status color for a colliding shape B.
const sf::Color shapeCollidingEdgeColor(137, 232, 177);

/// Color used to draw the minimum-translation-vector arrow.
const sf::Color normalColor(248, 207, 117);

/**
 * @brief Maps reference-canvas coordinates into the current window.
 */
struct Transform
{
    /// Uniform scale from reference coordinates to window pixels.
    float scale;

    /// Offset that centers the scaled reference canvas.
    sf::Vector2f offset;

    /**
     * @brief Transforms an SFML point into window coordinates.
     * @param value Point in reference-canvas coordinates.
     * @return Point in window coordinates.
     */
    sf::Vector2f point(const sf::Vector2f& value) const
    {
        return offset + value * scale;
    }

    /**
     * @brief Transforms a collision vector into window coordinates.
     * @param value Point in reference-canvas coordinates.
     * @return Point in window coordinates.
     */
    sf::Vector2f point(const Vec2& value) const
    {
        return offset + sf::Vector2f{value.x, value.y} * scale;
    }
};

/**
 * @brief Reference-canvas bounds for a collision test panel.
 */
struct Panel
{
    /// Left coordinate.
    float x;

    /// Top coordinate.
    float y;

    /// Panel width.
    float width;

    /// Panel height.
    float height;
};

/// Seven-row bitmap representation of a text glyph.
using Glyph = std::array<std::uint8_t, 7>;

/**
 * @brief Returns the 5-by-7 bitmap for an uppercase letter or supported symbol.
 * @param character Character to look up.
 * @return Seven row bitmasks, or an empty glyph when unsupported.
 */
Glyph glyphFor(char character)
{
    switch (character) {
    case 'A': return {{14, 17, 17, 31, 17, 17, 17}};
    case 'B': return {{30, 17, 17, 30, 17, 17, 30}};
    case 'C': return {{14, 17, 16, 16, 16, 17, 14}};
    case 'D': return {{30, 17, 17, 17, 17, 17, 30}};
    case 'E': return {{31, 16, 16, 30, 16, 16, 31}};
    case 'F': return {{31, 16, 16, 30, 16, 16, 16}};
    case 'G': return {{14, 17, 16, 23, 17, 17, 15}};
    case 'H': return {{17, 17, 17, 31, 17, 17, 17}};
    case 'I': return {{14, 4, 4, 4, 4, 4, 14}};
    case 'J': return {{7, 2, 2, 2, 18, 18, 12}};
    case 'K': return {{17, 18, 20, 24, 20, 18, 17}};
    case 'L': return {{16, 16, 16, 16, 16, 16, 31}};
    case 'M': return {{17, 27, 21, 21, 17, 17, 17}};
    case 'N': return {{17, 25, 21, 19, 17, 17, 17}};
    case 'O': return {{14, 17, 17, 17, 17, 17, 14}};
    case 'P': return {{30, 17, 17, 30, 16, 16, 16}};
    case 'Q': return {{14, 17, 17, 17, 21, 18, 13}};
    case 'R': return {{30, 17, 17, 30, 20, 18, 17}};
    case 'S': return {{15, 16, 16, 14, 1, 1, 30}};
    case 'T': return {{31, 4, 4, 4, 4, 4, 4}};
    case 'U': return {{17, 17, 17, 17, 17, 17, 14}};
    case 'V': return {{17, 17, 17, 17, 17, 10, 4}};
    case 'W': return {{17, 17, 17, 21, 21, 21, 10}};
    case 'X': return {{17, 17, 10, 4, 10, 17, 17}};
    case 'Y': return {{17, 17, 10, 4, 4, 4, 4}};
    case 'Z': return {{31, 1, 2, 4, 8, 16, 31}};
    case '0': return {{14, 17, 19, 21, 25, 17, 14}};
    case '1': return {{4, 12, 4, 4, 4, 4, 14}};
    case '2': return {{14, 17, 1, 2, 4, 8, 31}};
    case '3': return {{30, 1, 1, 14, 1, 1, 30}};
    case '4': return {{2, 6, 10, 18, 31, 2, 2}};
    case '5': return {{31, 16, 16, 30, 1, 1, 30}};
    case '6': return {{14, 16, 16, 30, 17, 17, 14}};
    case '7': return {{31, 1, 2, 4, 8, 8, 8}};
    case '8': return {{14, 17, 17, 14, 17, 17, 14}};
    case '9': return {{14, 17, 17, 15, 1, 1, 14}};
    case '-': return {{0, 0, 0, 31, 0, 0, 0}};
    case '|': return {{4, 4, 4, 4, 4, 4, 4}};
    case '/': return {{1, 2, 2, 4, 8, 8, 16}};
    case '.': return {{0, 0, 0, 0, 0, 12, 12}};
    case ':': return {{0, 12, 12, 0, 12, 12, 0}};
    default: return {};
    }
}

/**
 * @brief Appends a filled rectangle to a batched vertex array.
 * @param vertices Destination triangle array.
 * @param transform Reference-to-window coordinate transform.
 * @param x Rectangle's left coordinate.
 * @param y Rectangle's top coordinate.
 * @param width Rectangle width.
 * @param height Rectangle height.
 * @param color Rectangle color.
 */
void appendRectangle(
    sf::VertexArray& vertices,
    const Transform& transform,
    float x,
    float y,
    float width,
    float height,
    sf::Color color)
{
    const sf::Vector2f topLeft = transform.point(sf::Vector2f{x, y});
    const sf::Vector2f topRight =
        transform.point(sf::Vector2f{x + width, y});
    const sf::Vector2f bottomRight =
        transform.point(sf::Vector2f{x + width, y + height});
    const sf::Vector2f bottomLeft =
        transform.point(sf::Vector2f{x, y + height});
    vertices.append(sf::Vertex{topLeft, color});
    vertices.append(sf::Vertex{topRight, color});
    vertices.append(sf::Vertex{bottomRight, color});
    vertices.append(sf::Vertex{topLeft, color});
    vertices.append(sf::Vertex{bottomRight, color});
    vertices.append(sf::Vertex{bottomLeft, color});
}

/**
 * @brief Appends bitmap text to a batched vertex array.
 * @param vertices Destination triangle array.
 * @param transform Reference-to-window coordinate transform.
 * @param text Text to append.
 * @param x Text's left coordinate.
 * @param y Text's top coordinate.
 * @param pixelSize Size of one bitmap-font pixel.
 * @param color Text color.
 */
void appendText(
    sf::VertexArray& vertices,
    const Transform& transform,
    const std::string& text,
    float x,
    float y,
    float pixelSize,
    sf::Color color)
{
    float cursor = x;
    for (char character : text) {
        const Glyph glyph = glyphFor(character);
        for (std::size_t row = 0U; row < glyph.size(); ++row) {
            for (unsigned int column = 0U; column < 5U; ++column) {
                const unsigned int mask = 1U << (4U - column);
                if ((glyph[row] & mask) != 0U) {
                    appendRectangle(
                        vertices,
                        transform,
                        cursor + static_cast<float>(column) * pixelSize,
                        y + static_cast<float>(row) * pixelSize,
                        pixelSize,
                        pixelSize,
                        color);
                }
            }
        }
        cursor += pixelSize * 6.0F;
    }
}

/**
 * @brief Draws a test panel and highlights it when selected.
 * @param renderer Frame renderer.
 * @param transform Reference-to-window coordinate transform.
 * @param panel Panel bounds.
 * @param selected Whether this panel is selected.
 */
void drawPanel(
    Renderer& renderer,
    const Transform& transform,
    const Panel& panel,
    bool selected)
{
    sf::RectangleShape background(
        {panel.width * transform.scale, panel.height * transform.scale});
    background.setPosition(transform.point(sf::Vector2f{panel.x, panel.y}));
    background.setFillColor(panelColor);
    background.setOutlineColor(selected ? selectedEdgeColor : panelEdgeColor);
    background.setOutlineThickness(selected ? 2.0F * transform.scale : transform.scale);
    renderer.draw(background);
}

/**
 * @brief Draws an axis-aligned box.
 * @param renderer Frame renderer.
 * @param transform Reference-to-window coordinate transform.
 * @param box Box geometry.
 * @param fill Interior color.
 * @param outline Border color.
 */
void drawAABB(
    Renderer& renderer,
    const Transform& transform,
    const AABB& box,
    sf::Color fill,
    sf::Color outline)
{
    sf::RectangleShape shape(
        {(box.max.x - box.min.x) * transform.scale,
         (box.max.y - box.min.y) * transform.scale});
    shape.setPosition(transform.point(box.min));
    shape.setFillColor(fill);
    shape.setOutlineColor(outline);
    shape.setOutlineThickness(2.0F * transform.scale);
    renderer.draw(shape);
}

/**
 * @brief Draws a circle.
 * @param renderer Frame renderer.
 * @param transform Reference-to-window coordinate transform.
 * @param circle Circle geometry.
 * @param fill Interior color.
 * @param outline Border color.
 */
void drawCircle(
    Renderer& renderer,
    const Transform& transform,
    const Circle& circle,
    sf::Color fill,
    sf::Color outline)
{
    sf::CircleShape shape(circle.radius * transform.scale);
    shape.setOrigin({circle.radius * transform.scale, circle.radius * transform.scale});
    shape.setPosition(transform.point(circle.center));
    shape.setFillColor(fill);
    shape.setOutlineColor(outline);
    shape.setOutlineThickness(2.0F * transform.scale);
    renderer.draw(shape);
}

/**
 * @brief Draws a convex polygon.
 * @param renderer Frame renderer.
 * @param transform Reference-to-window coordinate transform.
 * @param polygon Polygon geometry.
 * @param fill Interior color.
 * @param outline Border color.
 */
void drawPolygon(
    Renderer& renderer,
    const Transform& transform,
    const Polygon& polygon,
    sf::Color fill,
    sf::Color outline)
{
    sf::ConvexShape shape;
    shape.setPointCount(polygon.vertices.size());
    for (std::size_t index = 0U; index < polygon.vertices.size(); ++index) {
        shape.setPoint(index, transform.point(polygon.vertices[index]));
    }
    shape.setFillColor(fill);
    shape.setOutlineColor(outline);
    shape.setOutlineThickness(2.0F * transform.scale);
    renderer.draw(shape);
}

/**
 * @brief Draws the minimum translation vector for a collision.
 * @param renderer Frame renderer.
 * @param transform Reference-to-window coordinate transform.
 * @param shapeBCenter Center of shape B, which the vector moves.
 * @param result Collision details.
 */
void drawNormal(
    Renderer& renderer,
    const Transform& transform,
    const Vec2& shapeBCenter,
    const CollisionResult& result)
{
    if (!result.collided) {
        return;
    }

    const Vec2 mtv = result.getMTV();
    const float length = mtv.length();
    if (length <= 1.0e-4F) {
        return;
    }

    const Vec2 direction = mtv * (1.0F / length);
    const Vec2 perpendicular = direction.perp();
    const Vec2 start = shapeBCenter;
    const Vec2 end = shapeBCenter + mtv;
    const Vec2 leftWing =
        end - direction * 8.0F + perpendicular * 4.0F;
    const Vec2 rightWing =
        end - direction * 8.0F - perpendicular * 4.0F;

    sf::VertexArray arrow(sf::PrimitiveType::Lines, 6U);
    arrow[0] = sf::Vertex{transform.point(start), normalColor};
    arrow[1] = sf::Vertex{transform.point(end), normalColor};
    arrow[2] = sf::Vertex{transform.point(end), normalColor};
    arrow[3] = sf::Vertex{transform.point(leftWing), normalColor};
    arrow[4] = sf::Vertex{transform.point(end), normalColor};
    arrow[5] = sf::Vertex{transform.point(rightWing), normalColor};
    renderer.draw(arrow);
}

/**
 * @brief Builds a polygon by translating local vertices to a world position.
 * @param center Polygon base position.
 * @param localVertices Vertices relative to the base position.
 * @param offset Additional translation for the movable polygon.
 * @return Polygon with translated vertices.
 */
Polygon makePolygon(
    const Vec2& center,
    const std::array<Vec2, 7>& localVertices,
    const Vec2& offset = {0.0F, 0.0F})
{
    Polygon polygon;
    polygon.vertices.reserve(localVertices.size());
    for (const Vec2& vertex : localVertices) {
        polygon.vertices.push_back(center + vertex + offset);
    }
    return polygon;
}
}

/// @copydoc IGame::handleInput()
void SampleGame::handleInput(const Input& input)
{
    constexpr std::array<sf::Keyboard::Key, 4> selectKeys{{
        sf::Keyboard::Key::Num1,
        sf::Keyboard::Key::Num2,
        sf::Keyboard::Key::Num3,
        sf::Keyboard::Key::Num4,
    }};
    for (std::size_t index = 0U; index < selectKeys.size(); ++index) {
        if (input.isKeyPressed(selectKeys[index])) {
            selectedTest_ = index;
        }
    }

    const bool left = input.isKeyPressed(sf::Keyboard::Key::Left) ||
        input.isKeyPressed(sf::Keyboard::Key::A);
    const bool right = input.isKeyPressed(sf::Keyboard::Key::Right) ||
        input.isKeyPressed(sf::Keyboard::Key::D);
    const bool up = input.isKeyPressed(sf::Keyboard::Key::Up) ||
        input.isKeyPressed(sf::Keyboard::Key::W);
    const bool down = input.isKeyPressed(sf::Keyboard::Key::Down) ||
        input.isKeyPressed(sf::Keyboard::Key::S);
    movementDirection_ = {
        static_cast<float>(right) - static_cast<float>(left),
        static_cast<float>(down) - static_cast<float>(up),
    };

    if (input.isKeyPressed(sf::Keyboard::Key::R)) {
        offsets_.fill({0.0F, 0.0F});
    }
}

/// @copydoc IGame::update()
void SampleGame::update(float deltaSeconds)
{
    Vec2& offset = offsets_[selectedTest_];
    offset = offset + movementDirection_ * (movementSpeed * deltaSeconds);
    offset.x = std::clamp(offset.x, -maximumOffsetX, maximumOffsetX);
    offset.y = std::clamp(offset.y, -maximumOffsetY, maximumOffsetY);
}

/// @copydoc IGame::render()
void SampleGame::render(Renderer& renderer)
{
    const sf::Vector2u windowSize = renderer.getSize();
    if (windowSize.x == 0U || windowSize.y == 0U) {
        return;
    }

    const float width = static_cast<float>(windowSize.x);
    const float height = static_cast<float>(windowSize.y);
    const float scale = std::min(
        width / referenceWidth, height / referenceHeight);
    const Transform transform{
        scale,
        {(width - referenceWidth * scale) * 0.5F,
         (height - referenceHeight * scale) * 0.5F},
    };
    const std::array<Panel, 4> panels{{
        {20.0F, 72.0F, 450.0F, 200.0F},
        {490.0F, 72.0F, 450.0F, 200.0F},
        {20.0F, 286.0F, 450.0F, 200.0F},
        {490.0F, 286.0F, 450.0F, 200.0F},
    }};
    const std::array<std::string, 4> headings{{
        "1 AABB VS AABB",
        "2 CIRCLE VS CIRCLE",
        "3 POLY VS POLY",
        "4 CIRCLE VS POLY",
    }};

    renderer.beginFrame(backgroundColor);
    sf::VertexArray text(sf::PrimitiveType::Triangles);
    appendText(text, transform, "COLLISION LAB", 24.0F, 14.0F, 3.0F, textColor);
    appendText(
        text, transform, "ARROWS/WASD MOVE B  |  1-4 SELECT  |  R RESET",
        24.0F, 48.0F, 2.0F, mutedTextColor);

    for (std::size_t index = 0U; index < panels.size(); ++index) {
        const Panel& panel = panels[index];
        const Vec2 center{
            panel.x + panel.width * 0.5F,
            panel.y + 126.0F,
        };
        const Vec2 offset = offsets_[index];
        CollisionResult result;
        Vec2 shapeBCenter = center;
        const sf::Color shapeBFill =
            shapeCollidingColor;
        drawPanel(renderer, transform, panel, index == selectedTest_);

        if (index == 0U) {
            const AABB a{
                {center.x - 96.0F, center.y - 35.0F},
                {center.x + 10.0F, center.y + 35.0F},
            };
            const AABB b{
                {center.x - 12.0F + offset.x, center.y - 27.0F + offset.y},
                {center.x + 84.0F + offset.x, center.y + 27.0F + offset.y},
            };
            result = CollisionDetector::checkAABB(a, b);
            shapeBCenter = b.center();
            drawAABB(renderer, transform, a, shapeAColor, shapeAEdgeColor);
            drawAABB(
                renderer, transform, b,
                result.collided ? shapeBFill : shapeSeparatedColor,
                result.collided ? shapeCollidingEdgeColor : shapeSeparatedEdgeColor);
        } else if (index == 1U) {
            const Circle a{{center.x - 34.0F, center.y}, 43.0F};
            const Circle b{
                {center.x + 27.0F + offset.x, center.y + offset.y},
                36.0F,
            };
            result = CollisionDetector::checkCircleToCircle(a, b);
            shapeBCenter = b.center;
            drawCircle(renderer, transform, a, shapeAColor, shapeAEdgeColor);
            drawCircle(
                renderer, transform, b,
                result.collided ? shapeBFill : shapeSeparatedColor,
                result.collided ? shapeCollidingEdgeColor : shapeSeparatedEdgeColor);
        } else if (index == 2U) {
            const std::array<Vec2, 7> verticesA{{
                {-48.0F, -28.0F}, {-20.0F, -43.0F}, {14.0F, -34.0F},
                {45.0F, -5.0F}, {34.0F, 31.0F}, {-6.0F, 42.0F},
                {-47.0F, 15.0F},
            }};
            const std::array<Vec2, 7> verticesB{{
                {-43.0F, -27.0F}, {-14.0F, -43.0F}, {22.0F, -35.0F},
                {46.0F, -4.0F}, {37.0F, 31.0F}, {-7.0F, 42.0F},
                {-44.0F, 13.0F},
            }};
            const Polygon a = makePolygon(
                {center.x - 39.0F, center.y}, verticesA);
            const Polygon b = makePolygon(
                {center.x + 29.0F, center.y + 3.0F}, verticesB, offset);
            result = CollisionDetector::checkPolygonToPolygon(a, b);
            shapeBCenter = b.center();
            drawPolygon(renderer, transform, a, shapeAColor, shapeAEdgeColor);
            drawPolygon(
                renderer, transform, b,
                result.collided ? shapeBFill : shapeSeparatedColor,
                result.collided ? shapeCollidingEdgeColor : shapeSeparatedEdgeColor);
        } else {
            const Circle a{{center.x - 39.0F, center.y}, 39.0F};
            const std::array<Vec2, 7> verticesB{{
                {-43.0F, -24.0F}, {-13.0F, -42.0F}, {24.0F, -35.0F},
                {45.0F, -4.0F}, {33.0F, 32.0F}, {-9.0F, 41.0F},
                {-43.0F, 13.0F},
            }};
            const Polygon b = makePolygon(
                {center.x + 27.0F, center.y + 2.0F}, verticesB, offset);
            result = CollisionDetector::checkCircleToPolygon(a, b);
            shapeBCenter = b.center();
            drawCircle(renderer, transform, a, shapeAColor, shapeAEdgeColor);
            drawPolygon(
                renderer, transform, b,
                result.collided ? shapeBFill : shapeSeparatedColor,
                result.collided ? shapeCollidingEdgeColor : shapeSeparatedEdgeColor);
        }

        appendText(
            text, transform, headings[index],
            panel.x + 16.0F, panel.y + 13.0F, 2.0F, textColor);
        std::ostringstream status;
        if (result.collided) {
            status << "HIT  DEPTH " << std::fixed << std::setprecision(1)
                   << result.depth;
        } else {
            status << "NO HIT";
        }
        appendText(
            text, transform, status.str(),
            panel.x + 16.0F, panel.y + 34.0F, 2.0F,
            result.collided ? shapeCollidingEdgeColor : shapeSeparatedEdgeColor);
        drawNormal(renderer, transform, shapeBCenter, result);
    }

    appendText(
        text, transform, "BLUE IS A  GREEN B COLLIDES  RED B SEPARATED",
        24.0F, 506.0F, 2.0F, mutedTextColor);
    renderer.draw(text);
    renderer.endFrame();
}
