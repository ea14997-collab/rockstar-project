#include "raylib.h"

#include "assets.h"
#include "globals.h"
#include "graphics.h"
#include "track.h"

void update()
{
    switch (programState) {
    case menuState:
        // TODO
        if(IsKeyPressed(KEY_ENTER)){
            programState = playingState;
            startTime = std::chrono::steady_clock::now() + std::chrono::milliseconds(trackSpacing);
        }
        break;
    case playingState:
        for (int key = KEY_ONE; key <= KEY_FOUR; key++) {
            if (IsKeyPressed(key))
                registerKeyPress(key);
        }

        checkForLateKeys();

        if (dtmsSince(startTime) > track[trackSize - 1].timestamp + trackSpacing) {
            // TODO
            programState = endState;
        }

        break;
    case endState:
        if (IsKeyPressed(KEY_ENTER)) {
            // TODO
            score = 0;
            combo = 0;
            maxCombo = 0;
            misses = 0;
            perfectCount = 0;
            goodCount = 0;
            badCount = 0;
            lastGradeText = "";
            unloadTrack();
            loadTrack();
            programState = menuState;
        }
        break;
    }
}

void draw()
{
    switch (programState) {
    case menuState:
        drawMenu();
        break;
    case playingState:
        drawFretboard();
        drawKeys();
        drawScore();
        drawFeedback();
        break;
    case endState:
        drawEndScreen();
        break;
    }
}

int main()
{
    SetConfigFlags(FLAG_VSYNC_HINT);
    InitWindow(1280, 720, "Rockstar");
    SetTargetFPS(60);
    HideCursor();

    InitAudioDevice();
    InitGraphics();
    loadImages();
    loadSounds();
    loadFonts();
    loadTrack();

    while (!WindowShouldClose()) {
        update();

        BeginDrawing();

        ClearBackground(BLACK);
        draw();

        EndDrawing();
    }

    unloadTrack();
    unloadFonts();
    unloadSounds();
    unloadImages();
    CloseAudioDevice();
    CloseWindow();

    return 0;
}
