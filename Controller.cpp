#include "Controller.hpp"
#include "raylib.h"
#include "BoardLayout.hpp"
#include <iostream>

namespace MineSweeper {


	void Controller::handleInput(BoardModel& model) {




	     if (IsKeyDown('r') || IsKeyDown('R'))
		{
			model.InitBoard();
		}


	
		int cell = BoardLayout::cellAt(GetMousePosition());

		if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && model.CellArray[cell].type != Cell::Type::flagged)
		{
			
			if (!model.CellArray[cell].mine)
			{
				
				model.CellArray[cell].SetType(Cell::Type::revealed);

				std::cout << cell;
				//	model.tryMove(*cell);
			}
		
			
		}

		if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON) && model.CellArray[cell].type != Cell::Type::revealed)
		{

			if (!model.CellArray[cell].mine)
			{

				model.CellArray[cell].SetType(Cell::Type::revealed);

				std::cout << cell;
				//	model.tryMove(*cell);
			}


		}


	}
}