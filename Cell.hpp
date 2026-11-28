#pragma once

namespace MineSweeper {

    class Cell {
    public:
        enum class Type {
            mine,
            hidden,
            revealed,
            flagged
        };
        int adjacentMines = {0};
        Type type;


        Cell(Type type = Type::hidden)
            : type{ type } {
        }
    
         

        void SetMineCount(int amount);
        void SetType(Type type);

    };
};