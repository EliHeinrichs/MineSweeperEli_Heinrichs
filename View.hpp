#pragma once
#include "interfaces.hpp"
#include "raylib.h"

namespace MineSweeper {
    class View : public IView {
    public:

        static Texture2D hiddenTexture;
        static Texture2D revealedTexture;
        static Texture2D bombTexture;
        static Texture2D flagTexture;
        static Texture2D questionTexture;
        static Texture2D smileyFace;
        static Texture2D shockedFace;
        static Texture2D deadFace;

        // public variables for game visual margins




        /** @brief Render the current model using already loaded resources. */
        void draw(const BoardModel& model) override;
        static Color GetColor(int dispNumber);
   
        Texture2D SetTile(const BoardModel& model,int tile);
        void setupTextures();
        void unloadTextures();
        /** @brief Window width in pixels, available before view construction. */
        static int windowW();
        /** @brief Window height in pixels, available before view construction. */
        static int windowH();
    };
}