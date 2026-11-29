#include "BoardModel.hpp"
#include "Cell.hpp"
#include "raylib.h"
#include <array>
#include <iostream>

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
    std::array<int, 8> BoardModel::getAdjacentCells(int index)
    {
        std::array<int, 8> adjacent;
        adjacent.fill(-1);

        if (!isIDValid(index))
            return adjacent;

        int row = index / BoardX;
        int col = index % BoardX;

        int count = 0;

        for (int y = -1; y <= 1; y++)
        {
            for (int x = -1; x <= 1; x++)
            {
                if (x == 0 && y == 0)
                {
                    continue;
                }
                int newRow = row + y;
                int newCol = col + x;

                if (newRow >= 0 && newRow < BoardY &&
                    newCol >= 0 && newCol < BoardX)
                {
                    adjacent[count++] = newRow * BoardX + newCol;
                }
            }
        }

        return adjacent;
    }

    void BoardModel::InitBoard()
    {
        for (int i = 0; i < BoardX * BoardY; i++)
        {
            CellArray[i].type = Cell::Type::hidden;
            CellArray[i].adjacentMines = 0;
        }

        // Place mines
        int placed = 0;

        while (placed < bombCount)
        {
            int index = GetRandomValue(0, BoardX * BoardY - 1);

            if (!CellArray[index].mine)
            {
                CellArray[index].MakeMine();
                placed++;
            }
        }

        // Count adjacent mines
        for (int i = 0; i < BoardX * BoardY; i++)
        {
            if (!CellArray[i].mine)
            {
                CellArray[i].adjacentMines = countAdjacentMines(i);
            }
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




    int BoardModel::countAdjacentMines(int index)
    {
        int count = 0;

        for (int adjacent : getAdjacentCells(index))
        {
            if (adjacent == -1)
            {
                continue;
            }
            if (CellArray[adjacent].mine)
            { 
                count++;
            }
        }

        return count;
    }


    void BoardModel::cellClicked(int index) const
    {
         
        if(CellArray[index].mine)
        {
			state() = BoardModel::GameState::Lost;
            return;
        }   
        CellArray[index].type = Cell::Type::revealed;
    }

}