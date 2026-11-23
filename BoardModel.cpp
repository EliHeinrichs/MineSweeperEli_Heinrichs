#include "BoardModel.hpp"
#include "Cell.hpp";
#include <array>
#include <algorithm>
#include <iostream>

namespace MineSweeper {
    static constexpr int BoardX = 9;
    static constexpr int BoardY = 9;
    static constexpr int bombCount = 8;

    void BoardModel::reset() {
        //board = StartingBoard;
    }
   static std::array<std::array<Cell, BoardY>, BoardX> CellArray;


    BoardModel::GameState BoardModel::state() const {
       // if (isSolved()) return GameState::Solved;

        // TODO (student): Use canMove() to detect when no legal moves remain.
        // Check for a solution first: the solved board also has no legal moves.


        //check to see if any viable moves are available

 

        // there are no viable moves and you have lost

        return GameState::Lost;
    }



    Cell BoardModel::cellAt(Vector2 id) const {
        //return isIDValid(id) ? board[id] : Cell::Empty;
    }



    bool BoardModel::isIDValid(Vector2 id) {
        return true;
    }

    void InitBoard()
    {
        int currentSlot = 0;

        for (int x = 0; x <= BoardModel::BoardX; x++)
        {
            for (int y = 0; y <= BoardModel::BoardY; y++)
            {
                BoardModel::CellArray[currentSlot] = {Cell(Vector2(x,y),Cell::Type::hidden)};
    
            }
        }


    }

 
  

}