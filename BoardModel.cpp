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
    float BoardModel::timer;
    int BoardModel::mineCounter;


    bool BoardModel::debugLive = false;

    int bombIndex[BoardModel::bombCount];
      
    BoardModel::BoardModel()
    {
        reset();
    }

    void BoardModel::reset()
    {
        CellArray = std::array<Cell, BoardModel::BoardX* BoardModel::BoardY>{};
       
        leftClicks = 0;
        rightClicks = 0;
       
        InitBoard();
    }



    BoardModel::GameState BoardModel::state() const {
        if (isSolved())
        {
            return GameState::Won;
        }
        // TODO (student): Use canMove() to detect when no legal moves remain.
        // Check for a solution first: the solved board also has no legal moves.


        //check to see if any viable moves are available

      
        for (Cell cell : CellArray)
        {
            if (cell.mine && cell.type == Cell::Type::revealed)
            {

                // mark this cell for add on kill
                for (Cell updateCell : CellArray)
                {
                    if (updateCell.mine && updateCell.type != Cell::Type::flagged)
                    {
                        updateCell.SetType(Cell::Type::revealed);
                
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



    void BoardModel::cascadeReveal(int index)
    {
        // Ignore invalid indexes
        if (!isIDValid(index))
        {
            return;
        }

        // Don't reveal cells that are already revealed, flagged, or mines
        if (CellArray[index].type != Cell::Type::hidden)
        {
            return;
        }

        // Reveal this cell
        CellArray[index].SetType(Cell::Type::revealed);

        // If this cell has a number, stop cascading from it
        if (CellArray[index].adjacentMines > 0)
        {
            return;
        }
        // If it's a zero, reveal all surrounding cells
        for (int adjacent : getAdjacentCells(index))
        {
            if (adjacent == -1)
            {
                continue;
            }

            if (CellArray[adjacent].type == Cell::Type::hidden)
            {
                cascadeReveal(adjacent);
            }
        }
    }

    void BoardModel::cellClicked(int index)
    {
        leftClicks++;
 
        if (CellArray[index].adjacentMines == 0 && isIDValid(index) && !CellArray[index].mine)
        {


            cascadeReveal(index);
        
        } 
        if (CellArray[index].mine)
        {
            CellArray[index].BlewUp();
        }

        CellArray[index].type = Cell::Type::revealed;

    }

    void BoardModel::cellFlagged(int index)
    {
        rightClicks++;
        CellArray[index].SetFlag();

   
        mineCounter = bombCount;
        for (Cell updateCell : BoardModel::CellArray)
        {
            if (updateCell.mine && updateCell.type == Cell::Type::flagged)
            {
                mineCounter--;

            }

        }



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