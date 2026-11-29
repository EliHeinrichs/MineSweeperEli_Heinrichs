#pragma once
#include <array>
#include "Cell.hpp"
#include <vector>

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

        std::array<int, 8> getAdjacentCells(int index);

        int countAdjacentMines(int index);
        void InitBoard();
        GameState state() const;
		void cellClicked(int index) const;
        Cell cellAt(int index) const;
        bool isIDValid(int index) const;
    };
    int bombIndex[];

}