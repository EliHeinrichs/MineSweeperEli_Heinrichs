#include "BoardModel.hpp"
#include "Cell.hpp"
#include "raylib.h"
#include <array>
#include <iostream>
#include <vector>


namespace MineSweeper {

    int BoardModel::BoardX = 9;
    int BoardModel::BoardY = 9;
    int BoardModel::bombCount = 10;

    bool  BoardModel::paused = false;
    std::vector<Cell> BoardModel::CellArray{};
    std::vector<Cell> BoardModel::UndoArray{};

    Sound BoardModel::revealed;
    Sound BoardModel::flagged;
    Sound BoardModel::bomb;
    Sound BoardModel::win;

    bool chording = false;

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


    void BoardModel::InitSounds()
    {
        BoardModel::revealed = LoadSound("resources/reveal.mp3");
        BoardModel::flagged = LoadSound("resources/flag.mp3");
        BoardModel::bomb = LoadSound("resources/bomb.mp3");
        BoardModel::win = LoadSound("resources/win.mp3");


    }
    void BoardModel::UnloadSounds()
    {
        UnloadSound(BoardModel::revealed);
        UnloadSound(BoardModel::flagged);
        UnloadSound(BoardModel::bomb);
        UnloadSound(BoardModel::win);
    }

    bool BoardModel::debugLive = false;

    int bombIndex[];
      
    BoardModel::BoardModel()
    {
        reset();
    }



    void BoardModel::reset()
    {
        CellArray.clear();
        BoardModel::paused = false;
        leftClicks = 0;
        rightClicks = 0;
        timer = 0;
        mineCounter = bombCount;
        counter = 0;
        elapsedTime = 0.0f;

        InitBoard(-1);
    }

    void BoardModel::SetPause()
    {
        BoardModel::paused = !BoardModel::paused;
    }




    BoardModel::GameState BoardModel::state() const
    {


        if (isSolved())
        {
            return GameState::Won;
        }

        for (const Cell& cell : CellArray)
        {
            if (cell.mine && cell.type == Cell::Type::revealed)
            {
                return GameState::Lost;
            }
        }

        if (BoardModel::paused)
        {
            return GameState::Paused;
        }

        return GameState::Playing;
    }

    void BoardModel::revealAllMines()
    {
        for (Cell& cell : CellArray)
        {
            if (cell.mine && cell.type != Cell::Type::flagged)
            {
                cell.SetType(Cell::Type::revealed);
            }
        }
    }

    void BoardModel::InitBoard(int firstClick)
    {
        CellArray.clear();
        CellArray.resize(BoardX * BoardY);
        mineCounter = bombCount;
        // Initialize cells
        for (int i = 0; i < CellArray.size(); i++)
        {
            CellArray[i].type = Cell::Type::hidden;
            CellArray[i].mine = false;
            CellArray[i].adjacentMines = 0;
        }

        // Place mines
        int placed = 0;

        while (placed < bombCount)
        {
            int index = GetRandomValue(0, CellArray.size() - 1);

            if (!CellArray[index].mine && index != firstClick)
            {
                CellArray[index].MakeMine();
                placed++;
            }
        }

        // Count adjacent mines
        for (int i = 0; i < CellArray.size(); i++)
        {
            if (!CellArray[i].mine)
            {
                CellArray[i].adjacentMines = countAdjacentMines(i);
            }
        }

        UndoArray = CellArray;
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
            if (CellArray[adjacent].type == Cell::Type::hidden)
            {
                cascadeReveal(adjacent);
            }
        }
    }

    void BoardModel::cellClicked(int index)
    {
        if (!chording)
        {
            UndoArray = CellArray;
        }
        if (!isIDValid(index))
        {
            return;
        }

        if (CellArray[index].type != Cell::Type::hidden)
        {
            return;
        }

        if (leftClicks == 0)
        {
            InitBoard(index);
        }

        PlaySound(revealed);
 
        leftClicks++;
        currentSelectedIndex = index;

        if (CellArray[index].mine)
        {
            PlaySound(bomb);
            CellArray[index].BlewUp();
            CellArray[index].SetType(Cell::Type::revealed);
            return;
        }

        cascadeReveal(index);


        if (isSolved())
        {
            PlaySound(BoardModel::win);
        }
    }

    void BoardModel::chordCell(int index)
    {
        chording = true;
        UndoArray = CellArray;


        if (CellArray[index].type == Cell::Type::revealed && CellArray[index].adjacentMines > 0)
        {

            int flaggedCells = 0;
            for (int cell : getAdjacentCells(index))
            {
                if (CellArray[cell].type == Cell::Type::flagged)
                {
                    flaggedCells++;
                }
            }

            if (flaggedCells == countAdjacentMines(index))
            {
                std::cout << "chords";
                for (int cell : getAdjacentCells(index))
                {
                    if (CellArray[cell].type != Cell::Type::flagged)
                    {
                        cellClicked(cell);

                    }
                }
            }
        }

        chording = false;
    }

    void BoardModel::cellFlagged(int index)
    {
        if (!chording)
        {
            UndoArray = CellArray;
        }
        if (!isIDValid(index))
        {
            return;
        }

        rightClicks++;

        CellArray[index].SetFlag();
        currentSelectedIndex = index;

        mineCounter = bombCount;

        for (Cell& updateCell : CellArray)
        {
            if (updateCell.type == Cell::Type::flagged)
            {
                PlaySound(flagged);
                mineCounter--;
            }
        }

    }

    
    std::vector<int> BoardModel::getAdjacentCells(int index)
    {
        std::vector<int> adjacent;

        if (!isIDValid(index))
        {
            return adjacent;
        }

        int row = index / BoardX;
        int col = index % BoardX;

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
                    adjacent.push_back(newRow * BoardX + newCol);
                }
            }
        }

        return adjacent;
    }
}