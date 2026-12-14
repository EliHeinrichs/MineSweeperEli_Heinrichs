#include "Controller.hpp"
#include "raylib.h"
#include "BoardLayout.hpp"
#include <iostream>

namespace MineSweeper {


	void Controller::handleInput(BoardModel& model) {






		if (IsKeyDown('q') || IsKeyDown('Q'))
		{
			model.debugLive = true;
		}
		else {
			model.debugLive = false;
		}




		if (IsKeyPressed('r') || IsKeyPressed('R'))
		{
			model.reset();
		}



		 
		 if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
		 {
			 BoardLayout::hitFace(GetMousePosition(), model);
			 BoardLayout::hitDifficultyEasy(GetMousePosition(), model);
			 BoardLayout::hitDifficultyMiddle(GetMousePosition(), model);
			 BoardLayout::hitDifficultyHard(GetMousePosition(), model);
			 BoardLayout::hitPause(GetMousePosition(), model);
			 BoardLayout::hitUndo(GetMousePosition(), model);
		 }

	
		 if (model.state() == BoardModel::GameState::Playing)
		 {


			 if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && !IsMouseButtonPressed(MOUSE_RIGHT_BUTTON))
			 {
				 if (model.isIDValid(BoardLayout::cellAt(GetMousePosition())))
				 {
					 int cell = BoardLayout::cellAt(GetMousePosition());
					 model.isKeyboardMode = false;

					 model.cellClicked(cell);


					 std::cout << cell;
				 }
			 }
			 else if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && IsMouseButtonPressed(MOUSE_RIGHT_BUTTON) || IsMouseButtonPressed(MOUSE_BUTTON_MIDDLE))
			 {
				 if (model.isIDValid(BoardLayout::cellAt(GetMousePosition())))
				 {
					 int cell = BoardLayout::cellAt(GetMousePosition());
					 model.isKeyboardMode = false;
					 model.chordCell(cell);

		
				 }
			 }

			 if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON) && !IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
			 {
				 if (model.isIDValid(BoardLayout::cellAt(GetMousePosition())))
				 {
					 int cell = BoardLayout::cellAt(GetMousePosition());
					 model.isKeyboardMode = false;
					 model.cellFlagged(cell);

					 BoardLayout::hitFace(GetMousePosition(), model);
				 }

			 }
		
			 if (IsKeyPressed('w') || IsKeyPressed('W'))
			 {
				 model.isKeyboardMode = true;
				 if (model.isIDValid(model.currentSelectedIndex - BoardModel::BoardY))
				 {
					 model.currentSelectedIndex -= BoardModel::BoardY;
				 }
			 }
			 else if (IsKeyPressed('a') || IsKeyPressed('A'))
			 {
				 model.isKeyboardMode = true;
				 if (model.isIDValid(model.currentSelectedIndex - 1))
				 {
					 model.currentSelectedIndex -= 1;
				 }
			 }
			 else if (IsKeyPressed('s') || IsKeyPressed('S'))
			 {
				 model.isKeyboardMode = true;
				 if (model.isIDValid(model.currentSelectedIndex + BoardModel::BoardY))
				 {
					 model.currentSelectedIndex += BoardModel::BoardY;
				 }
			 }
			 else if (IsKeyPressed('d') || IsKeyPressed('D'))
			 {
				 model.isKeyboardMode = true;
				 if (model.isIDValid(model.currentSelectedIndex + 1))
				 {
					 model.currentSelectedIndex += 1;
				 }
			 }
			 else if (IsKeyPressed(KEY_SPACE))
			 {
				 model.isKeyboardMode = true;
				 if (model.isIDValid(model.currentSelectedIndex))
				 {
					 model.cellClicked(model.currentSelectedIndex);
				 }
			 }
			 else if (IsKeyPressed('f') || IsKeyPressed('F'))
			 {
				 model.isKeyboardMode = true;
				 if (model.isIDValid(model.currentSelectedIndex))
				 {
					 model.cellFlagged(model.currentSelectedIndex);
				 }
			 }
			 else if (IsKeyPressed(KEY_ENTER))
			 {
				 model.isKeyboardMode = true;
				 if (model.isIDValid(model.currentSelectedIndex))
				 {
					 model.chordCell(model.currentSelectedIndex);
				 }
			 }

		 }
	}
}