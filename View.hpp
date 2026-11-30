#pragma once
#include "interfaces.hpp"
#include "raylib.h"

namespace MineSweeper {
    class View : public IView {
    public:

        // public variables for game visual margins


        /** @brief Render the current model using already loaded resources. */
        void draw(const BoardModel& model) override;
        static Color GetColor(int dispNumber);
        static  Texture2D hiddenTexture;
        static  Texture2D revealedTexture;
        void setupTextures();
        void unloadTextures();
        /** @brief Window width in pixels, available before view construction. */
        static int windowW();
        /** @brief Window height in pixels, available before view construction. */
        static int windowH();
    };
}