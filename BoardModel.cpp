#include "BoardModel.hpp"
#include "Cell.hpp"

int randomNumber(int min, int max) {
    const int range = max - min + 1;
    return rand() % range + min;
}

namespace MineSweeper {


    std::array<Cell, BoardModel::BoardX* BoardModel::BoardY>
        BoardModel::CellArray{};
    int bombIndex[];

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

    
        for (int r = 0; r <= bombCount; r++)
        {
       
            int placer = randomNumber(0,CellArray.size()-1);
            CellArray[placer].MakeMine();

         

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