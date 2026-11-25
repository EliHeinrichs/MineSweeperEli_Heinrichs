#include "BoardModel.hpp"

namespace MineSweeper {

    std::array<Cell, BoardModel::BoardX* BoardModel::BoardY>
        BoardModel::CellArray{};

    BoardModel::BoardModel()
    {
        reset();
    }

    void BoardModel::reset()
    {
        InitBoard();
    }

    void BoardModel::InitBoard()
    {
        for (int i = 0; i < BoardX * BoardY; i++)
        {
            CellArray[i] = Cell(Cell::Type::hidden);
        }
    }

    Cell BoardModel::cellAt(int index) const
    {
        if (isIDValid(index))
            return CellArray[index];

        return Cell(Cell::Type::hidden);
    }

    bool BoardModel::isIDValid(int index) const
    {
        return index >= 0 && index < BoardX * BoardY;
    }

}