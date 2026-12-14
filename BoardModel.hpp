#pragma once
#include <array>
#include "Cell.hpp"
#include <vector>
#include "raylib.h"

namespace MineSweeper {
    class BoardModel {
    public:
        static int BoardX;
        static int BoardY;
        static int bombCount;

        static std::vector<Cell> CellArray;
        static std::vector<Cell> UndoArray;
 
        static Sound revealed;
        static Sound flagged;
        static Sound bomb;
       static Sound win;
       static bool paused;
       static bool contrastMode;
       static int adjustableSize;

        // Initialize with runtime value passed to constructor

         enum class GameState {
            Playing,
            Won,
            Lost,
            Paused,
        };

        GameState state() const;
        BoardModel();  // Constructor
        static int leftClicks;
        static int rightClicks;
        static int mineCounter;
        static int currentSelectedIndex;
        static bool isKeyboardMode;
        void reset();

        void chordCell(int index);
        static void SetPause();
        void InitSounds();
        void UnloadSounds();
        void revealAllMines();
        std::vector<int> getAdjacentCells(int index);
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