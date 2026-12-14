#pragma once
#include <optional> // std::optional &  std::nullopt in cellAt()
#include "raylib.h"
#include "BoardModel.hpp"

namespace MineSweeper {
    class BoardLayout {
    public:
        static float CellSize;
        static constexpr float Left = 100.0f;
        static constexpr float Top = 100.0f;
        static float CellSizeModifier;


        static Rectangle board();
        static Rectangle cellRect(int index);
        static int cellAt(Vector2 point);
		static void hitFace(Vector2 point, BoardModel& model);
        static void hitDifficultyEasy(Vector2 point, BoardModel& model);
        static void hitDifficultyMiddle(Vector2 point, BoardModel& model);
        static void hitDifficultyHard(Vector2 point, BoardModel& model);
        static void hitPause(Vector2 point, BoardModel& model);
        static void hitUndo(Vector2 point, BoardModel& model);

    };


}