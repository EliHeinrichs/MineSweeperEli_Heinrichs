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

		 if (IsKeyDown('d') || IsKeyDown('D'))
		 {
			 model.debugLive = true;
		 }
		 else {
			 model.debugLive = false;
		 }


	
		 if (model.state() == BoardModel::GameState::Playing)
		 {

			 if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && model.isIDValid(BoardLayout::cellAt(GetMousePosition())))
			 {
				 int cell = BoardLayout::cellAt(GetMousePosition());


				 model.cellClicked(cell);


				 //	model.tryMove(*cell);


				 std::cout << cell;

			 }

			 if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON) && model.isIDValid(BoardLayout::cellAt(GetMousePosition())))
			 {
				 int cell = BoardLayout::cellAt(GetMousePosition());

				 model.CellArray[cell].SetFlag();
				 //	model.tryMove(*cell);



			 }

		 }
	}
}