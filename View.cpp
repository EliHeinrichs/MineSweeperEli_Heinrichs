#include "View.hpp"
#include "BoardLayout.hpp"

#include <string>

namespace MineSweeper {
	/*
	// returns a char indicating if its a frog a toad or the space, used to read weather to display a circle or rect
	char cellSymbol(const BoardModel::Cell cell) {
		switch (cell) {
		case Cell::Frog: return 'F';
		case BoardModel::Cell::Toad: return 'T';
		case BoardModel::Cell::Empty: return '.';
		default: return 'X';
		}
	} */

	// gets the layouts rect params and sets them for display
	static constexpr float top{ BoardLayout::Top };
	static constexpr float cellSize{ BoardLayout::CellSize };
	static constexpr  float left{ BoardLayout::Left };
	/*
	void View::draw(const BoardModel& model) {
		ClearBackground(RAYWHITE);



		// title text
		DrawText("Toads & Frogs!", 20, 0, 40, DARKGRAY);

		// TODO: Draw the board and game status.

		//this draws a rect for each index of board size, these are the outlines for the toads and frogs
		for (int index{ 0 }; index < BoardModel::BoardSize; ++index) {

			// check with the layout to see if the mouse is hovering this indexes rect, then draw a red or black rect accordingly
			if (BoardLayout::cellAt(GetMousePosition()) == index)
			{
				DrawRectangleLines(left + cellSize * index, top, cellSize, cellSize, RED);
			}
			else {
				DrawRectangleLines(left + cellSize * index, top, cellSize, cellSize, BLACK);
			}

			// instruction text, format used to place the boardsize var
			DrawText(TextFormat("%i", index + 1), left + cellSize * index + cellSize / 2,
				top * 2, 25, DARKGRAY);
		}

		// draw all the toads and frogs, using cellsymbol to sypher if it should draw a brown circle or green square
		for (int index{ 0 }; index < BoardModel::BoardSize; ++index) {

			if (cellSymbol(model.cellAt(index)) == 'F')
			{
				DrawCircle(left + cellSize * index + cellSize / 2, top + +cellSize / 2, cellSize / 2, DARKBROWN);

			}
			else if (cellSymbol(model.cellAt(index)) == 'T')
			{

				DrawCircle(left + cellSize * index + cellSize / 2, top + cellSize / 2, cellSize / 2, DARKGREEN);

			}
		}

		// instruction text, format used to place the boardsize var
		DrawText(TextFormat("1..%i move;  R restart", model.BoardModel::BoardSize), 25, top / 1.5, 25, DARKGRAY);


		// Change intruction text based on model status
		if (model.isSolved()) {
			DrawText("Solved! Press R to restart.", left, top + cellSize * 3, 30, BLUE);
		}
		else if (model.state() == BoardModel::GameState::Lost)
		{
			DrawText("Lost! Press R to restart.", left, top + cellSize * 3, 30, RED);

		}
		else {
			DrawText("Choose a piece to move.", left, top + cellSize * 3, 30, DARKGRAY);
		} 

	} 
	*/
	int View::windowW() { return 1200; }
	int View::windowH() { return 600; }
}