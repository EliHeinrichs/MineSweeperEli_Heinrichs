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

				 switch (model.CellArray[cell].type)
				 {
				     case Cell::Type::hidden:
						 model.CellArray[cell].SetType(Cell::Type::flagged);
					    break;
					case Cell::Type::flagged:
						model.CellArray[cell].SetType(Cell::Type::question);
						break;
					case Cell::Type::question:
						model.CellArray[cell].SetType(Cell::Type::hidden);
						break;
				 }





				 //	model.tryMove(*cell);



			 }

		 }
	}
}