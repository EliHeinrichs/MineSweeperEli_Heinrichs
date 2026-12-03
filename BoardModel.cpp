#include "BoardModel.hpp"
#include "Cell.hpp"
#include "raylib.h"
#include <array>
#include <iostream>
#include <vector>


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
    float timer = 0;
    int BoardModel::mineCounter = BoardModel::bombCount;
    bool BoardModel::isKeyboardMode = false;
    int BoardModel::currentSelectedIndex = 0;
    float elapsedTime = 0.0f;
    int counter = 0;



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
        timer = 0;
        mineCounter = bombCount;
        counter = 0;
        elapsedTime = 0.0f;
        InitBoard(0);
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

    void BoardModel::InitBoard(int firstClick)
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

            if (!newArray[index].mine && index != firstClick)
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



    int BoardModel::CountDown(BoardModel::GameState state)
    {
        if (leftClicks > 0 && state == GameState::Playing)
        {

            float dt = GetFrameTime();
            elapsedTime += dt;
            timer += dt;

            if (timer >= 1.0f)
            {
                timer -= 1.0f;
                return counter++;
            }
        }
        return counter;
    }



    void BoardModel::cascadeReveal(int index)
    {

        if (!isIDValid(index))
        {
            return;
        }


        if (CellArray[index].type != Cell::Type::hidden)
        {
            return;
        }


        CellArray[index].SetType(Cell::Type::revealed);


        if (CellArray[index].adjacentMines > 0)
        {
            return;
        }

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
        if (leftClicks == 0)
        {
             InitBoard(index);
        }
        leftClicks++;
        currentSelectedIndex = index;

 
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
        currentSelectedIndex = index;
   
        mineCounter = bombCount;
        for (Cell updateCell : BoardModel::CellArray)
        {
            if (updateCell.type == Cell::Type::flagged)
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