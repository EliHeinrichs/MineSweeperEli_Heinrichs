#pragma once
#include <optional> // std::optional &  std::nullopt in cellAt()
#include "raylib.h"

namespace MineSweeper {
    struct BoardLayout {
        static constexpr float CellSize = 80.0f; // Width and height of each cell in pixels.
        static constexpr float Left = 20.0f;     // Window x coord of the board's left edge.
        static constexpr float Top = 80.0f;      // Window y coord of the board's top edge.

        /** @brief Raylib screen rectangle that perfectly wraps all N cells. */
        static Rectangle board();

        /** @brief Screen rectangle of a zero-based cell. Assertion: The index must be valid. */
        static Rectangle cellRect(Vector2 id);

        /** @brief Zero-based cell under a point, or nullopt if the point is off the board.
         *
         * Example @code
         * if (std::optional<int> cell{ FrogToad::BoardLayout::cellAt(GetMousePosition()) }) {
         *     std::cout << "The mouse is over cell " << *cell << "!\n";
         * } else {
         *     std::cout << "The mouse is not over a cell.\n";
         * }
         * @endcode
         */
        static std::optional<Vector2> cellAt(Vector2 point);
    };
}