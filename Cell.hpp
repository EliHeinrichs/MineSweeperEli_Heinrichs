#pragma once
#include "raylib.h"
#include "BoardModel.hpp"

namespace MineSweeper {

    class Cell {
    public:
        enum class Type {
            mine,
            hidden,
            revealed,
            flagged,
        };

        Type type;

        Cell(Type type = Type::hidden)
            : type{ type }
        {
        }

        void MakeMine();
    };

};