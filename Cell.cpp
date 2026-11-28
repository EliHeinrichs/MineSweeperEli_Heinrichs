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
   
}