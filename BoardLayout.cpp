#include "BoardLayout.hpp"
#include "BoardModel.hpp"
#include <cassert>
namespace MineSweeper {
    static constexpr float CellSize = 80.0f; // Width and height of each cell in pixels.
    static constexpr float Left = 50.0f;     // Window x coord of the board's left edge.
    static constexpr float Top = 100;      // Window y coord of the board's top edge.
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

		Rectangle faceRect = { Left + (BoardModel::BoardX * CellSize / 2) - CellSize / 2, Top - CellSize, CellSize, CellSize };
        if (CheckCollisionPointRec(point, faceRect))
        {
            model.reset();
        }
	}

    void BoardLayout::hitDifficultyEasy(Vector2 point, BoardModel& model)
    {

        Rectangle hitRect = { (BoardLayout::Left * 1.5f + BoardModel::BoardX * BoardLayout::CellSize) ,
            BoardLayout::CellSize ,
            BoardLayout::CellSize * 2.4 , BoardLayout::CellSize / 1.5 };
        if (CheckCollisionPointRec(point, hitRect))
        {
            model.BoardX = 8;
            model.BoardY = 8;
            model.bombCount = 10;
            model.reset();
        }
    }
    void BoardLayout::hitDifficultyMiddle(Vector2 point, BoardModel& model)
    {

        Rectangle hitRect = { (BoardLayout::Left * 1.5f + BoardModel::BoardX * BoardLayout::CellSize) ,
            BoardLayout::CellSize * 2 ,
            BoardLayout::CellSize * 2.4 , BoardLayout::CellSize / 1.5 };
        if (CheckCollisionPointRec(point, hitRect))
        {
            model.BoardX = 16;
            model.BoardY = 16;
            model.bombCount = 40;
            model.reset();
        }
    }
    void BoardLayout::hitDifficultyHard(Vector2 point, BoardModel& model)
    {

        Rectangle hitRect = { (BoardLayout::Left * 1.5f + BoardModel::BoardX * BoardLayout::CellSize) ,
            BoardLayout::CellSize * 3 ,
            BoardLayout::CellSize * 2.4 , BoardLayout::CellSize / 1.5 };
        if (CheckCollisionPointRec(point, hitRect))
        {
            model.BoardX = 30;
            model.BoardY = 16;
            model.bombCount = 99;
            model.reset();
        }
    }
}