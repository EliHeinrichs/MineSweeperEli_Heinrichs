#include "BoardLayout.hpp"
#include "BoardModel.hpp"
#include <cassert> // assert() in cellRect()
namespace MineSweeper {
    static constexpr float CellSize = 80.0f; // Width and height of each cell in pixels.
    static constexpr float Left = 50.0f;     // Window x coord of the board's left edge.
    static constexpr float Top = 100;      // Window y coord of the board's top edge.
    Rectangle BoardLayout::board() {
        // TODO by You.
        // return rectangle using the above params that are also fed into the raylib view
        return  { Left,Top, CellSize * BoardModel::BoardSize,CellSize };
    }

    Rectangle BoardLayout::cellRect(int index) {
        // Assert that the index is valid:
        assert(index >= 0 && index < BoardModel::BoardSize);

        // TODO by You.
         // returns the rect for each slot on the board using the params above and the index input
        return { Left + CellSize * index, Top, CellSize,CellSize };
    }

    std::optional<int> BoardLayout::cellAt(Vector2 point) {
        // TODO by You. 

        // do not continue unless the point is on the board,CheckCollisionPointRec() is a c++ bool that returns if the vector overlaps the rect
        if (CheckCollisionPointRec(point, board()))
        {

            //iterate through each rect on the board and return what index is hovered
            for (int i = 0; i <= BoardModel::BoardSize; i++)
            {
                if (CheckCollisionPointRec(point, cellRect(i)))
                {
                    return i;
                    //draw line
                }

            }
        }
        else {

            // Return nullopt only when the point is off the board. You can use board() to detect this.
            return std::nullopt;
        }
    }
}