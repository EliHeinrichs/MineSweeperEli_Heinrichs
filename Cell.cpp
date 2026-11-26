#include "Cell.hpp"
#include <vector>
#include "BoardLayout.hpp"

namespace MineSweeper {
    void Cell::MakeMine()
    {
        type = Type::mine;
    }

   
}