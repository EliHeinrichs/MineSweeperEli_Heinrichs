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
	
	void View::draw(const BoardModel& model) {
		ClearBackground(RAYWHITE);

		// title text
		DrawText("MineSweeper", 20, 0, 40, DARKGRAY);



		//this draws a rect for each index of board size, these are the outlines for the toads and frogs
		for (int index{ 0 }; index < BoardModel::CellArray.size(); ++index) {


			// check with the layout to see if the mouse is hovering this indexes rect, then draw a red or black rect accordingly


			if (BoardLayout::cellAt(GetMousePosition()) == index)
			{
				DrawRectangleRec(BoardLayout::cellRect(index), RED);
				DrawRectangleLinesEx(BoardLayout::cellRect(index), 2, RED);
			}
			else {

				if (model.cellAt(index).mine)
				{
					DrawRectangleRec(BoardLayout::cellRect(index), BLUE);
					DrawRectangleLinesEx(BoardLayout::cellRect(index), 2, BLACK);
				}
				else {
					DrawRectangleRec(BoardLayout::cellRect(index), GRAY);
					DrawRectangleLinesEx(BoardLayout::cellRect(index), 2, BLACK);


				}
		
			}
			if (model.cellAt(index).type == Cell::Type::revealed)
			{
				switch (model.cellAt(index).adjacentMines)
				{
				case 1:
					DrawText(
						TextFormat("%d", model.cellAt(index).adjacentMines),
						BoardLayout::cellRect(index).x + BoardLayout::CellSize / 2.7,
						BoardLayout::cellRect(index).y + BoardLayout::CellSize / 4,
						40,
						SKYBLUE
					);
					break;
				case 2:
					DrawText(
						TextFormat("%d", model.cellAt(index).adjacentMines),
						BoardLayout::cellRect(index).x + BoardLayout::CellSize / 2.7,
						BoardLayout::cellRect(index).y + BoardLayout::CellSize / 4,
						40,
						GREEN
					);
					break;
				case 3:
					DrawText(
						TextFormat("%d", model.cellAt(index).adjacentMines),
						BoardLayout::cellRect(index).x + BoardLayout::CellSize  /2.7,
						BoardLayout::cellRect(index).y + BoardLayout::CellSize / 4,
						40,
						RED
					);
					break;
				case 4:
					DrawText(
						TextFormat("%d", model.cellAt(index).adjacentMines),
						BoardLayout::cellRect(index).x + BoardLayout::CellSize / 2.7,
						BoardLayout::cellRect(index).y + BoardLayout::CellSize / 4,
						40,
						DARKBLUE
					);
					break;
				case 5:			DrawText(
					TextFormat("%d", model.cellAt(index).adjacentMines),
					BoardLayout::cellRect(index).x + BoardLayout::CellSize / 2.7
					BoardLayout::cellRect(index).y + BoardLayout::CellSize / 4,
					40,
					BROWN
				);
					break;
				case 6:
					DrawText(
						TextFormat("%d", model.cellAt(index).adjacentMines),
						BoardLayout::cellRect(index).x + BoardLayout::CellSize / 2.7,
						BoardLayout::cellRect(index).y + BoardLayout::CellSize / 4,
						40,
						BLUE
					);
					break;
				case 7:
					DrawText(
						TextFormat("%d", model.cellAt(index).adjacentMines),
						BoardLayout::cellRect(index).x + BoardLayout::CellSize / 2.7,
						BoardLayout::cellRect(index).y + BoardLayout::CellSize / 4,
						40,
						BLACK
					);
					break;
				case 8:
					DrawText(
						TextFormat("%d", model.cellAt(index).adjacentMines),
						BoardLayout::cellRect(index).x + BoardLayout::CellSize / 2.7,
						BoardLayout::cellRect(index).y + BoardLayout::CellSize / 4,
						40,
						GRAY
					);
					break;
				default:
					break;
			}
	
			}
			
		}

	} 
	
	int View::windowW() { return left * 2 + BoardModel::BoardX *BoardLayout::CellSize; }
	int View::windowH() {return top *2 + BoardModel::BoardY * BoardLayout::CellSize;}
}