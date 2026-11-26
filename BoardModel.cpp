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
 
       
            bombIndex[r] = placer;
            CellArray[placer].SetType(Cell::Type::mine);

        }

        for (int j = 0; j < CellArray.size(); j++)
        {
            if (CellArray[j].type != Cell::Type::mine)
            {
                CellArray[j].SetMineCount(countAdjacentMines(j));
                CellArray[j].SetType(Cell::Type::hidden);
               // std::cout << CellArray[j].adjacentMines << "\n";
         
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


    std::array<int,8> BoardModel::getAdjacentCells(int index)
    {
        std::array<int, 8> adjacent = {};

        if (!isIDValid(index))
        {
            return adjacent;
        }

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


                if (newRow >= 0 && newRow < BoardY && newCol >= 0 && newCol < BoardX)
                {
                    adjacent[count++] = newRow * BoardX + newCol;
                }
   
            }
        }

        return adjacent;
    }

    int BoardModel::countAdjacentMines(int index) 
    {
        int count = 0;

        for (int adjacent : getAdjacentCells(index))
        {
            if (CellArray[adjacent].type == Cell::Type::mine)
            {
                count++;
            }
        }
        return count;
    }
}