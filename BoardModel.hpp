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
            Lost,
            Menu,
            Pause,
        };

        static std::array<Cell, BoardX* BoardY> CellArray;
        GameState state() const;
        BoardModel();  // Constructor
        static int leftClicks;
        static int rightClicks;
        static int mineCounter;
        static int currentSelectedIndex;
        static bool isKeyboardMode;
        void reset();

        std::array<int, 8> getAdjacentCells(int index);
        static bool debugLive;
        int countAdjacentMines(int index);
        void InitBoard(int firstClick);
        static int CountDown(BoardModel::GameState state);
		void cellClicked(int index);
        void cellFlagged(int index);
        Cell cellAt(int index) const;
        bool isIDValid(int index) const;
        void cascadeReveal(int index);
    };
    int bombIndex[];

}