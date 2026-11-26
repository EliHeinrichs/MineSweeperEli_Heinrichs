#include "Controller.hpp"
#include "raylib.h"
#include "BoardLayout.hpp"
#include <iostream>

namespace MineSweeper {


	void Controller::handleInput(BoardModel& model) {




	     if (IsKeyDown('r') || IsKeyDown('R'))
		{
			model.reset();
		}


		int cell = BoardLayout::cellAt(GetMousePosition());

		if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
		{
			
			model.cellAt(cell).SetType(Cell::Type::revealed);

			//	model.tryMove(*cell);
			
		}




	}
}