#include "BoardLayout.hpp"
#include "BoardModel.hpp"
#include <cassert>
namespace MineSweeper {
    float BoardLayout::CellSize = 80.0f; // Width and height of each cell in pixels.
    static constexpr float Left = 50.0f;     // Window x coord of the board's left edge.
    static constexpr float Top = 100;      // Window y coord of the board's top edge.

    float BoardLayout::CellSizeModifier = 10.0f;
    
    Rectangle BoardLayout::board()
    {
        return {
            Left,
            Top,
            CellSize * BoardModel::BoardX,
            CellSize * BoardModel::BoardY
        };
    }

    Rectangle BoardLayout::cellRect(int index)
    {
        assert(index >= 0 && index < BoardModel::BoardX * BoardModel::BoardY);

        int column = index % BoardModel::BoardX;
        int row = index / BoardModel::BoardX;

        return {
            Left + column * CellSize,
            Top + row * CellSize,
            CellSize,
            CellSize
        };
    }

    int BoardLayout::cellAt(Vector2 point)
    {
        for (int i = 0; i < BoardModel::BoardX * BoardModel::BoardY; i++)
        {
            if (CheckCollisionPointRec(point, cellRect(i)))
            {
                return i;
            }
        }

        return -1;
    }

	void BoardLayout::hitFace(Vector2 point, BoardModel& model)
	{

		Rectangle faceRect = { Left + (8 * 80 / 2) - 80 / 2, Top - 80, 80, 80 };
        if (CheckCollisionPointRec(point, faceRect))
        {
          
            model.reset();
        }
	}

    void BoardLayout::hitDifficultyEasy(Vector2 point, BoardModel& model)
    {

        Rectangle hitRect = { (Left * 1.5f + 700) ,
            630 ,
            80 * 2.4f , 80 / 1.5f };

        if (CheckCollisionPointRec(point, hitRect))
        {
            model.BoardX = 9;
            model.BoardY = 9;
            model.bombCount = 10;
            BoardLayout::CellSize = 80.0f;
            BoardLayout::CellSizeModifier = 10.0f;
            model.reset();
        }
    }
    void BoardLayout::hitDifficultyMiddle(Vector2 point, BoardModel& model)
    {

        Rectangle hitRect = { (Left * 1.5f + 700) ,
            690 ,
            80 * 2.4f , 80 / 1.5f };
        if (CheckCollisionPointRec(point, hitRect))
        {
            model.BoardX = 16;
            model.BoardY = 16;
            model.bombCount = 40;
            BoardLayout::CellSize = 40.0f;
            BoardLayout::CellSizeModifier = 20.0f;
            model.reset();
        }
    }
    void BoardLayout::hitDifficultyHard(Vector2 point, BoardModel& model)
    {

        Rectangle hitRect = { (Left * 1.5f + 700) ,
            750,
            80 * 2.4f , 80 / 1.5f };
        if (CheckCollisionPointRec(point, hitRect))
        {
            model.BoardX = 30;
            model.BoardY = 16;
            model.bombCount = 99;
            BoardLayout::CellSize = 32.0f;
            BoardLayout::CellSizeModifier = 30.0f;
            model.reset();
        }
    }

    void BoardLayout::hitPause(Vector2 point, BoardModel& model)
    {

        Rectangle hitRect = { (Left * 1.5f + 700) ,
                    400 ,
                80 * 2.4f , 80 / 1.5f };

        if (CheckCollisionPointRec(point, hitRect))
        {
            model.SetPause();
   
        }
    }

    void BoardLayout::hitUndo(Vector2 point, BoardModel& model)
    {
        
        Rectangle hitRect = { (Left * 1.5f + 700) ,
                    200 ,
                80 * 2.4f , 80 / 1.5f };

        if (CheckCollisionPointRec(point, hitRect))
        {
            model.CellArray = model.UndoArray;
            model.mineCounter = model.bombCount;

            for (Cell& cell : model.CellArray)
            {
                if (cell.type == Cell::Type::flagged)
                {
                    model.mineCounter--;
                }
            }

          

        }
    }
}