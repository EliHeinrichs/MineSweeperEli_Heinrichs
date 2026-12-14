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
	static float cellSize{ BoardLayout::CellSize };
	static constexpr  float left{ BoardLayout::Left };
	
	Texture2D View::hiddenTexture{};
	Texture2D View::revealedTexture{};
	Texture2D View::bombTexture{};
	Texture2D View::flagTexture{};
	Texture2D View::questionTexture{};
	Texture2D View::smileyFace{};
	Texture2D View::shockedFace{};
	Texture2D View::deadFace{};


	Texture2D activeFace = View::smileyFace;



	void View::setupTextures()
	{
		 hiddenTexture = { LoadTexture("resources/tile_Hidden.png") };
		 revealedTexture = { LoadTexture("resources/tile_Revealed.png") };
		 bombTexture = { LoadTexture("resources/tile_Bomb.png") };
		 flagTexture = { LoadTexture("resources/tile_Flag.png") };
		 questionTexture = { LoadTexture("resources/tile_Question.png") };
		 shockedFace = { LoadTexture("resources/smile_Face.png") };
		 smileyFace = { LoadTexture("resources/shock_Face.png") };
		 deadFace = { LoadTexture("resources/skull_Face.png") };
	}

	void View::unloadTextures()
	{
		UnloadTexture(hiddenTexture);
		UnloadTexture(revealedTexture);
		UnloadTexture(bombTexture);
		UnloadTexture(flagTexture);
		UnloadTexture(questionTexture);
		UnloadTexture(shockedFace);
		UnloadTexture(smileyFace);
		UnloadTexture(deadFace);

	}
	
	void View::draw(const BoardModel& model) {
		ClearBackground(RAYWHITE);

		// title tex
		DrawText("MineSweeper", 4, 0, 20, DARKGRAY);



		Rectangle sourceRec = { 0.0f, 0.0f,  800.0f,  800.0f };
		Rectangle destRec = { (left + BoardModel::BoardX * cellSize / 2) - cellSize / 2, 0 ,cellSize,cellSize };

		Vector2 origin = { (float)destRec.width / 800, (float)destRec.height / 800 };
		DrawTexturePro(activeFace, sourceRec, destRec, origin, 0, WHITE);

		DrawRectangleRec({ (left + BoardModel::BoardX * cellSize / 2) + cellSize / 1.1f, 
			cellSize / 4,
			cellSize * 2.4f,
			cellSize/1.5f}, LIGHTGRAY);

		DrawText(TextFormat("Time: %d", model.CountDown(model.state())), 
			(left + BoardModel::BoardX * cellSize / 2) + cellSize, cellSize/ 3, 40, DARKGRAY);

		DrawRectangleRec({ (left + BoardModel::BoardX * cellSize / 2) - cellSize * 3.3f ,
			cellSize /4 ,
			cellSize * 2.4f , cellSize/1.5f }, 
			LIGHTGRAY);

		DrawText(TextFormat("Mines: %d", model.mineCounter), (left + BoardModel::BoardX * cellSize / 2) - cellSize * 3.2, 
			cellSize / 3, 40, DARKGRAY);





		DrawRectangleRec({ (left * 1.5f + BoardModel::BoardX * BoardLayout::CellSize) ,
			cellSize ,
			cellSize * 2.4f , cellSize / 1.5f },
			GREEN);

		DrawRectangleRec({ (left * 1.5f + BoardModel::BoardX * BoardLayout::CellSize) ,
	cellSize * 2 ,
	cellSize * 2.4f , cellSize / 1.5f },
			ORANGE);

				DrawRectangleRec({ (left * 1.5f + BoardModel::BoardX * BoardLayout::CellSize) ,
	cellSize * 3 ,
	cellSize * 2.4f , cellSize / 1.5f },
			RED);



		for (int index{ 0 }; index < BoardModel::CellArray.size(); ++index) {

			// check with the layout to see if the mouse is hovering this indexes rect, then draw a red or black rect accordingly

			Rectangle sourceRec = { 0.0f, 0.0f,  cellSize * 10, cellSize * 10 };
			Rectangle destRec = BoardLayout::cellRect(index);

			Vector2 origin = { (float)destRec.width / 800, (float)destRec.height / 800 };
			DrawTexturePro(SetTile(model, index), sourceRec, destRec, origin, 0, WHITE);

			if (model.cellAt(index).adjacentMines > 0 && model.cellAt(index).type == Cell::Type::revealed)
			{
				
				DrawText(
					TextFormat("%d", model.cellAt(index).adjacentMines),
					BoardLayout::cellRect(index).x + BoardLayout::CellSize / 2.6,
					BoardLayout::cellRect(index).y + BoardLayout::CellSize / 4,
					cellSize /2,
					GetColor(model.cellAt(index).adjacentMines));

			}

		
			
			if (!model.isKeyboardMode)
			{
				if (BoardLayout::cellAt(GetMousePosition()) == index)
				{
					DrawRectangleRec(BoardLayout::cellRect(index), { 0, 200, 0, 128 });
				}
			}
			else {
			
				if (model.currentSelectedIndex == index)
				{
					DrawRectangleRec(BoardLayout::cellRect(model.currentSelectedIndex), { 0, 200, 0, 100 });
				}
	
			}





			if (model.state() == BoardModel::GameState::Won && model.cellAt(index).mine)
			{
				activeFace = View::smileyFace;
				DrawText(  
					"You Won",
					left - BoardModel::BoardX / 2,
					top + BoardModel::BoardY * cellSize + cellSize / 2,
					40,
					BLACK);

				model.CellArray[index].SetType(Cell::Type::flagged);
				DrawText(TextFormat("Left Clicks: %d", BoardModel::leftClicks), left + BoardModel::BoardX * cellSize / 3, top + BoardModel::BoardY * cellSize + cellSize / 1.8, cellSize / 2.3f, DARKGRAY);
				DrawText(TextFormat("Right Clicks: %d", BoardModel::rightClicks), left + BoardModel::BoardX * cellSize / 1.5, top + BoardModel::BoardY * cellSize + cellSize / 1.8, cellSize / 2.3f, DARKGRAY);
		
			}
			else if (model.state() == BoardModel::GameState::Lost)
			{
				if( model.cellAt(index).mine)
				{

					model.CellArray[index].SetType(Cell::Type::revealed);


				}
				else {
					if (model.cellAt(index).type == Cell::Type::flagged)
					{

						DrawRectangleRec(BoardLayout::cellRect(index), { 255, 0, 0, 175 });
					}
				}
				activeFace = View::deadFace;
				DrawText(
					"You Lose",
					left - BoardModel::BoardX / 2,
					top + BoardModel::BoardY * cellSize + cellSize / 2,
					cellSize / 2,
					BLACK);
				
				DrawText(TextFormat("Left Clicks: %d", BoardModel::leftClicks), left + BoardModel::BoardX  * cellSize /3, top + BoardModel::BoardY * cellSize + cellSize / 1.8, cellSize / 2.3f, DARKGRAY);
				DrawText(TextFormat("Right Clicks: %d", BoardModel::rightClicks), left + BoardModel::BoardX * cellSize/ 1.5, top + BoardModel::BoardY * cellSize + cellSize / 1.8, cellSize / 2, DARKGRAY);
			}
			else if (model.state() == BoardModel::GameState::Playing) {

				activeFace = View::shockedFace;
				DrawText(
					"Avoid The Mines!",
					left - BoardModel::BoardX / 2,
					top + BoardModel::BoardY * cellSize + cellSize / 2,
					40,
					BLACK);
			}





			if (model.debugLive)
			{
				if (model.cellAt(index).mine)
				{
					DrawTexturePro(bombTexture, sourceRec, destRec, origin, 0, WHITE);
				}
				else {
					DrawTexturePro(revealedTexture, sourceRec, destRec, origin, 0, WHITE);
					if (model.cellAt(index).adjacentMines > 0)
					{
						DrawText(
							TextFormat("%d", model.cellAt(index).adjacentMines),
							BoardLayout::cellRect(index).x + BoardLayout::CellSize / 2.6,
							BoardLayout::cellRect(index).y + BoardLayout::CellSize / 4,
							40,
							GetColor(model.cellAt(index).adjacentMines));

					}
				}
			}

			if (model.cellAt(index).exploded)
			{
				DrawRectangleRec(BoardLayout::cellRect(index), { 255, 128, 0, 128 });
			}
		}

	


	} 



	Texture2D View::SetTile(const BoardModel& model, int tile)
	{
		switch (model.cellAt(tile).type)
		{
		case Cell::Type::flagged:
			return flagTexture;
			break;
		case Cell::Type::question:
			return questionTexture;
			break;
		case Cell::Type::hidden:
			return hiddenTexture;
			break;

		}

		//On win or loss show all mines
		if (model.cellAt(tile).mine && model.state() != BoardModel::GameState::Playing)
		{
			
			return bombTexture;
		}
		
    	return revealedTexture;
	}

	Color View::GetColor(int dispNumber)
	{

		switch (dispNumber)
		{
		case 1:
			return SKYBLUE;
			break;
		case 2:
			return GREEN;
			break;
		case 3:
			return RED;
			break;
		case 4:
			return DARKBLUE;
			break;
		case 5:
			return BROWN;
			break;
		case 6:
			return Color(0, 255, 240);
			break;
		case 7:
			return BLACK;
			break;
		case 8:
			return GRAY;
			break;
		default:
			return BLACK;
			break;
		}
	}

	
	int View::windowW() { return left * 2 + BoardModel::BoardX *BoardLayout::CellSize + left * 2; }
	int View::windowH() {return top *2 + BoardModel::BoardY * BoardLayout::CellSize;}
}