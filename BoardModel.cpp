#include "BoardModel.hpp"
#include "Cell.hpp"
#include "raylib.h"
#include <array>
#include <iostream>
#include <vector>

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

    bool isSolved()
    {

        for (Cell cell : BoardModel::CellArray)
        {
            if(!cell.mine && cell.type != Cell::Type::revealed)
            {
                return false;
           }
        } 
        return true;
    }

    std::vector<int> cascade{};
    std::vector<int> visited{};

    int BoardModel::leftClicks = 0;
    int BoardModel::rightClicks = 0;
    static float timer;


    bool BoardModel::debugLive = false;

    int bombIndex[BoardModel::bombCount];
      
    BoardModel::BoardModel()
    {
        reset();
    }

    void BoardModel::reset()
    {
        CellArray = std::array<Cell, BoardModel::BoardX* BoardModel::BoardY>{};
       
       
        InitBoard();
    }

    
    BoardModel::GameState BoardModel::state() const {
        if (isSolved())
        {
            for (Cell cell : BoardModel::CellArray)
            {
                if (cell.mine)
                {
                    cell.SetType(Cell::Type::flagged);
                }
      
            }
            return GameState::Won;
        }
        // TODO (student): Use canMove() to detect when no legal moves remain.
        // Check for a solution first: the solved board also has no legal moves.


        //check to see if any viable moves are available

        // iterate through all board elements and see if any can make a move, returning playing if true
        for (Cell cell : BoardModel::CellArray)
        {
            if (cell.mine && cell.type == Cell::Type::revealed)
            {
                // mark this cell for add on kill
                for (Cell updateCell : BoardModel::CellArray)
                {
                    if (updateCell.mine && updateCell.type != Cell::Type::flagged)
                    {
                        updateCell.SetType(Cell::Type::revealed);
                    }
                    else
                    {
                        if (updateCell.mine)
                        {
                            // highlight missplaced
                        }
                    }


                }

                return GameState::Lost;
            }
        }


        // there are no viable moves and you have lost

        return GameState::Playing;
    }

    void BoardModel::InitBoard()
    {

        std::array<Cell, BoardModel::BoardX* BoardModel::BoardY> newArray;
        for (int i = 0; i < BoardModel::BoardX * BoardModel::BoardY; i++)
        {
            newArray[i].type = Cell::Type::hidden;
        }

        // Place mines
        int placed = 0;

        while (placed < bombCount)
        {
            int index = GetRandomValue(0, CellArray.size() -1);

            if (!newArray[index].mine)
            {
                newArray[index].MakeMine();
                placed++;
            }
        }

        // Count adjacent mines


        CellArray = newArray;
        for (int i = 0; i < CellArray.size() - 1; i++)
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
        {
            return CellArray[index];
        }

        return Cell(Cell::Type::hidden);
    }

    bool BoardModel::isIDValid(int index) const
    {
        return index >= 0 && index < (BoardX * BoardY);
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



    void BoardModel::cascadeZeros(int index)
    {
 
   
        cascade.push_back(index);

        while (!cascade.empty())
        {
            int current = cascade[0];
            CellArray[current].SetType(Cell::Type::revealed);

            if (!CellArray[current].mine)
            {
                continue;
            }

           

            for (int cell : getAdjacentCells(index))
            {
                CellArray[cell].SetType(Cell::Type::revealed);
            }
            cascade.clear();
        }

        std::cout << "Stopped Cascade";
    }

    void BoardModel::cellClicked(int index)
    {
         
 
        if (CellArray[index].adjacentMines == 0 && isIDValid(index))
        {
            for (int cell : getAdjacentCells(index))
            {
                if(!CellArray[cell].mine)
                {
                    //cascadeZeros(cell);
          
                }
            }
      
        } 

        CellArray[index].type = Cell::Type::revealed;
        
    }

    

    std::array<int, 8> BoardModel::getAdjacentCells(int index)
    {
        std::array<int, 8> adjacent;
        adjacent.fill(index);
        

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

                if (newRow >= 0 && newRow < BoardY &&
                    newCol >= 0 && newCol < BoardX)
                {
                    adjacent[count++] = newRow * BoardX + newCol;
                }
            }
        }

        return adjacent;
    }
}