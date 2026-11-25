// MineSweeperEli_Heinrichs.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include "BoardModel.hpp"
#include "View.hpp"
#include "Controller.hpp"
#include "BoardLayout.hpp"
#include "raylib.h"

namespace MineSweeper {


    /** @brief Run the graphical game, handling input and drawing each frame. */
    int runRaylib() {
        BoardModel model;
       // Controller controller;
        BoardLayout layout;

        InitWindow(View::windowW(), View::windowH(), "Toads & Frogs - Raylib");
        SetTargetFPS(60);

        {   // Open a scope to control the lifetime of our RaylibView. 
            // The View's textures must live entirely within the Window's lifetime.
          //  View view;
            model.reset();
            
            while (!WindowShouldClose()) {
               // controller.handleInput(model);



                BeginDrawing();
                //view.draw(model);
                EndDrawing();
            }

        } // Destroy the view (and unload its textures) before closing the window.
        // Clean and ready to close.

        CloseWindow();
        return 0;
    }
}

int main() {
    return MineSweeper::runRaylib(); // Change to runRaylib() for Parts 1–3.
}
