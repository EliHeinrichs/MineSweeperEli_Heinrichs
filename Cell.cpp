#include "Cell.hpp"
#include <vector>
#include <iostream>


namespace MineSweeper {
    void Cell::SetType(Type newType)
    {
        type = newType;
 
    }
    void Cell::SetMineCount(int count)
    {
        adjacentMines = count;
    }

	void Cell::MakeMine()
	{
		mine = true;
	}
    void Cell::BlewUp()
    {
        exploded = true;
    }

    void Cell::SetFlag()
    {
        if (type != Type::revealed)
        {
            switch (type)
            {
            case Type::hidden:
                SetType(Cell::Type::flagged);
                break;
            case Type::flagged:
                SetType(Cell::Type::question);
                break;
            case Type::question:
                SetType(Cell::Type::hidden);
                break;
            
            }
        }
    }
   
}