#include "Cell.hpp"

namespace MineSweeper {
    void Cell::MakeMine()
    {
        type = Type::mine;
    }
}