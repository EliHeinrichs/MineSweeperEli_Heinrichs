#pragma once

namespace MineSweeper {

    class Cell {
    public:
        enum class Type {
            question,
            hidden,
            revealed,
            flagged,
        };
        int adjacentMines = {0};
        Type type;
        bool mine = false;


        Cell(Type type = Type::hidden)
            : type{ type } {
        }
    
         

        void SetMineCount(int amount);
        void SetType(Type type);

        void SetFlag();
        void MakeMine();

    };
};