#include "Cell.hpp"
#include <vector>


namespace MineSweeper {
    void Cell::MakeMine()
    {
        type = Type::mine;
    }
    void Cell::SetMineCount(int amount) {
       
        adjacentMines = amount;
    }
   
}