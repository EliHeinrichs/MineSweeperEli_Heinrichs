#include "BoardModel.hpp"
#include "Cell.hpp"
#include "raylib.h"


bool contains(int arr[], int size, int value) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == value) {
            return true;
        }
    }
    return false;
}
namespace MineSweeper {


    std::array<Cell, BoardModel::BoardX* BoardModel::BoardY>
        BoardModel::CellArray{};

    int bombIndex[BoardModel::bombCount];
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

    
        for (int r = 0; r < bombCount; r++)
        {
       
            int placer = GetRandomValue(0, CellArray.size() - 1);
           
            while (contains(bombIndex, bombCount, placer))
            {
                placer = GetRandomValue(0, CellArray.size() - 1);
            }
 
            CellArray[placer].MakeMine();
            bombIndex[r] = placer;

         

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