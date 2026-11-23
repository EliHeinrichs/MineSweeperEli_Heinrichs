#pragma once
#include "raylib.h"
#include "BoardModel.hpp"

namespace MineSweeper {

    class Cell {
    public:
        enum Type {
            mine,
            hidden,
            revealed,
            flagged,
        };
        Type type;

        Cell(Vector2 id, Type type) :
            type{ type } {
        }

        void MakeMine();
        //  int SetAdjacentMines(BoardModel& model);



    };

};