#pragma once
#include <array>
#include "Cell.hpp"


namespace MineSweeper {
    /** @brief Owns the board state, enforces movement rules, and calculates game status. */
    class BoardModel {
    public:
        static constexpr int BoardX = 9;
        static constexpr int BoardY = 9;
        static constexpr int bombCount = 8;
        /** All Tiles */
        static std::array<Cell, BoardX *BoardY> CellArray;
        static std::array<Vector2, CellArray.size()> CellKeys;

        enum class GameState { Playing, Solved, Lost };

        static constexpr void InitBoard();
        /** @brief Reset to the starting configuration. */
        void reset();

        /** @brief Returns game state. Unsolved boards report Playing until loss detection is implemented. */
        GameState state() const;



        /** @brief Return the cell at a zero-based index, or Cell::Empty if out of range. */
        Cell cellAt(Vector2 id) const;

    private:



        /** @brief Return whether index is in [0, BoardSize). */
        bool isIDValid(Vector2 id);



    };
}