#pragma once
#include "interfaces.hpp"
namespace MineSweeper {
    /** @brief Translates non-blocking Raylib input into model requests (student exercise). */
    class Controller : public IController {
    public:
        /** @brief Handle available input without waiting for a key. */
        void handleInput(BoardModel& model) override;
    };
}
