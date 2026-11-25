#pragma once
#include <array>
#include "Cell.hpp"

namespace MineSweeper {
    class BoardModel {
    public:
        static constexpr int BoardX = 9;
        static constexpr int BoardY = 9;
        static constexpr int bombCount = 10;
    
        enum class GameState {
            Playing,
            Won,
            Lost
        };

        static std::array<Cell, BoardX* BoardY> CellArray;

        BoardModel();  // Constructor

        void reset();
        void InitBoard();

        GameState state() const;
        Cell cellAt(int index) const;
        bool isIDValid(int index) const;
    };
    int bombIndex[];

}