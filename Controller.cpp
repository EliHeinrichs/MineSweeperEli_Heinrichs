#include "Controller.hpp"
#include "raylib.h"
#include "BoardLayout.hpp"
#include <conio.h>

namespace MineSweeper {


	void Controller::handleInput(BoardModel& model) {




	     if (IsKeyDown('r') || IsKeyDown('R'))
		{
			model.reset();
		}


		auto cell = BoardLayout::cellAt(GetMousePosition());

		if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
		{
			if (cell.has_value())
			{
			//	model.tryMove(*cell);
			}
		}




	}
}