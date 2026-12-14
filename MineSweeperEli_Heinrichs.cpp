#include "BoardModel.hpp"
#include "View.hpp"
#include "Controller.hpp"
#include "BoardLayout.hpp"
#include "raylib.h"

namespace MineSweeper {


    /** @brief Run the graphical game, handling input and drawing each frame. */
    int runRaylib() {
        BoardModel model;
        Controller controller;
        BoardLayout layout;

        InitWindow(View::windowW(), View::windowH(), "MineSweeperEH - Raylib");
        InitAudioDevice();


        Music music = LoadMusicStream("resources/music.mp3");
        SetMusicVolume(music, 0.8f);   // range [0.0f..1.0f]
        music.looping = true;
        PlayMusicStream(music);

        SetTargetFPS(60);

        {   // Open a scope to control the lifetime of our RaylibView. 
            // The View's textures must live entirely within the Window's lifetime.
            View view;
            view.setupTextures();
            model.InitSounds();

           // model.InitBoard();
            
            while (!WindowShouldClose()) {
                controller.handleInput(model);
                UpdateMusicStream(music);

                BeginDrawing();
                view.draw(model);
                EndDrawing();
            }

            view.unloadTextures();
            model.UnloadSounds();

        } // Destroy the view (and unload its textures) before closing the window.
        // Clean and ready to close.
        UnloadMusicStream(music);
        CloseAudioDevice();
        CloseWindow();
        return 0;
    }
}

int main() {
    return MineSweeper::runRaylib(); // Change to runRaylib() for Parts 1–3.
}



