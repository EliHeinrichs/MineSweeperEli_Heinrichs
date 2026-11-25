#include "BoardLayout.hpp"
#include "BoardModel.hpp"
#include <cassert>
namespace MineSweeper {
    static constexpr float CellSize = 80.0f; // Width and height of each cell in pixels.
    static constexpr float Left = 50.0f;     // Window x coord of the board's left edge.
    static constexpr float Top = 100;      // Window y coord of the board's top edge.
    Rectangle BoardLayout::board() {
      
      
        return  { Left,Top, CellSize * BoardModel::BoardX,CellSize * BoardModel::BoardY };
    }

    std::optional<int> BoardLayout::cellAt(Vector2 point)
    {
        if (!CheckCollisionPointRec(point, board()))
        {
            return std::nullopt;
        }

        // get position relative to the board
        int column = (point.x - Left) / CellSize;
        int row = (point.y - Top) / CellSize;

        // convert the 2D coordinates into 1D array index
        int index = row * BoardModel::BoardX + column;

        return index;
    }
}