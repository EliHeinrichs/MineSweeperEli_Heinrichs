#include "Controller.hpp"
#include "raylib.h"
#include "BoardLayout.hpp"
#include <conio.h>

namespace MineSweeper {


	void Controller::handleInput(BoardModel& model) {



		// this bring me great shame, but it works and my brain aint workin any better right now

		// when any of these inputs are pressed, they try the move
		if (IsKeyDown('1'))
		{
			model.tryMove('1' - '1');
		}
		else if (IsKeyDown('2'))
		{
			model.tryMove('2' - '1');
		}
		else if (IsKeyDown('3'))
		{
			model.tryMove('3' - '1');
		}
		else if (IsKeyDown('4'))
		{
			model.tryMove('4' - '1');
		}
		else if (IsKeyDown('5'))
		{
			model.tryMove('5' - '1');
		}
		else if (IsKeyDown('6'))
		{
			model.tryMove('6' - '1');
		}
		else if (IsKeyDown('7'))
		{
			model.tryMove('7' - '1');
		}
		else if (IsKeyDown('r') || IsKeyDown('R'))
		{
			model.reset();
		}
		auto cell = BoardLayout::cellAt(GetMousePosition());
		if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
		{
			if (cell.has_value())
			{
				model.tryMove(*cell);
			}
		}




	}
}