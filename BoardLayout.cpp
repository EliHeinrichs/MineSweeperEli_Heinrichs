#include "BoardLayout.hpp"
#include "BoardModel.hpp"
namespace MineSweeper {
    static constexpr float CellSize = 80.0f; // Width and height of each cell in pixels.
    static constexpr float Left = 50.0f;     // Window x coord of the board's left edge.
    static constexpr float Top = 100;      // Window y coord of the board's top edge.
    Rectangle BoardLayout::board() {
        // TODO by You.
        // return rectangle using the above params that are also fed into the raylib view
        return  { Left,Top, CellSize * BoardModel::BoardX,CellSize * BoardModel::BoardY };
    }

    Rectangle BoardLayout::cellRect(Vector2 id) {
      
        if (id.x >= 0 && id.y >= 0 && id.x < BoardModel::BoardX && id.y < BoardModel::BoardY)
        {
            return{};
        }
       
        // TODO by You.
         // returns the rect for each slot on the board using the params above and the index input
        return { Left + CellSize * id.x, Top + CellSize * id.y, CellSize,CellSize };
    }

    std::optional<Vector2> BoardLayout::cellAt(Vector2 point) {
        // TODO by You. 

        // do not continue unless the point is on the board,CheckCollisionPointRec() is a c++ bool that returns if the vector overlaps the rect
        if (CheckCollisionPointRec(point, board()))
        {

            //iterate through each rect on the board and return what index is hovered
            for (int i = 0; i <= BoardModel::CellArray.size(); i++)
            {
                if (CheckCollisionPointRec(point, cellRect(BoardModel::CellArray[i][])))
                {
                    return BoardModel::CellArray[i].cellId;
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