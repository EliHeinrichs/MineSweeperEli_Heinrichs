#include "Cell.hpp"
#include <vector>


namespace MineSweeper {
    void Cell::SetType(Type type)
    {
        type = type;
    }
    void Cell::SetMineCount(int amount) {
       
        adjacentMines = amount;
    }
   
}