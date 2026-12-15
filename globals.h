#ifndef GLOBALS_H
#define GLOBALS_H

#include <chrono>
#include <string>

#include "raylib.h"

// Mechanics
inline std::chrono::steady_clock::time_point startTime;
inline constexpr long long reactionEpsilon = 120; // ms; 240ms in total, but 120ms on either end
inline constexpr long long forgivenessEpsilon = 48; // ms
inline constexpr long long trackSpacing = 3000; // ms; buffer on either end of the track
inline size_t score = 0, combo = 0, maxCombo = 0, misses = 0;

inline size_t perfectCount = 0, goodCount = 0, badCount = 0;
inline std::string lastGradeText = "";
inline Color lastGradeColor = WHITE;
inline std::chrono::steady_clock::time_point lastGradeTime;

struct Pick {
    KeyboardKey type;
    long long timestamp;
};

inline const size_t track1Size = 88;
inline Pick track1[track1Size] = {
    { static_cast<KeyboardKey>(49), 0 }, { static_cast<KeyboardKey>(50), 409 }, { static_cast<KeyboardKey>(51), 818 }, { static_cast<KeyboardKey>(52), 1227 }, { static_cast<KeyboardKey>(49), 1909 }, { static_cast<KeyboardKey>(49), 2182 }, { static_cast<KeyboardKey>(50), 2591 }, { static_cast<KeyboardKey>(50), 2864 }, { static_cast<KeyboardKey>(51), 3272 }, { static_cast<KeyboardKey>(51), 3545 }, { static_cast<KeyboardKey>(52), 4091 }, { static_cast<KeyboardKey>(49), 4909 }, { static_cast<KeyboardKey>(49), 5182 }, { static_cast<KeyboardKey>(50), 5591 }, { static_cast<KeyboardKey>(50), 5864 }, { static_cast<KeyboardKey>(51), 6273 }, { static_cast<KeyboardKey>(51), 6546 }, { static_cast<KeyboardKey>(52), 6955 }, { static_cast<KeyboardKey>(51), 7364 }, { static_cast<KeyboardKey>(50), 7773 }, { static_cast<KeyboardKey>(49), 8045 }, { static_cast<KeyboardKey>(49), 8182 }, { static_cast<KeyboardKey>(49), 8318 }, { static_cast<KeyboardKey>(50), 8591 }, { static_cast<KeyboardKey>(50), 8727 }, { static_cast<KeyboardKey>(50), 8864 }, { static_cast<KeyboardKey>(51), 9136 }, { static_cast<KeyboardKey>(51), 9273 }, { static_cast<KeyboardKey>(51), 9409 }, { static_cast<KeyboardKey>(52), 9682 }, { static_cast<KeyboardKey>(49), 10364 }, { static_cast<KeyboardKey>(49), 10500 }, { static_cast<KeyboardKey>(49), 10636 }, { static_cast<KeyboardKey>(50), 10909 }, { static_cast<KeyboardKey>(50), 11045 }, { static_cast<KeyboardKey>(50), 11181 }, { static_cast<KeyboardKey>(51), 11454 }, { static_cast<KeyboardKey>(51), 11590 }, { static_cast<KeyboardKey>(51), 11727 }, { static_cast<KeyboardKey>(52), 12000 }, { static_cast<KeyboardKey>(49), 12818 }, { static_cast<KeyboardKey>(49), 12955 }, { static_cast<KeyboardKey>(49), 13091 }, { static_cast<KeyboardKey>(50), 13364 }, { static_cast<KeyboardKey>(50), 13500 }, { static_cast<KeyboardKey>(50), 13637 }, { static_cast<KeyboardKey>(51), 13909 }, { static_cast<KeyboardKey>(51), 14046 }, { static_cast<KeyboardKey>(51), 14182 }, { static_cast<KeyboardKey>(52), 14454 }, { static_cast<KeyboardKey>(52), 14591 }, { static_cast<KeyboardKey>(52), 14727 }, { static_cast<KeyboardKey>(51), 15000 }, { static_cast<KeyboardKey>(51), 15136 }, { static_cast<KeyboardKey>(51), 15272 }, { static_cast<KeyboardKey>(52), 15545 }, { static_cast<KeyboardKey>(52), 15682 }, { static_cast<KeyboardKey>(52), 15818 }, { static_cast<KeyboardKey>(51), 16091 }, { static_cast<KeyboardKey>(51), 16227 }, { static_cast<KeyboardKey>(51), 16363 }, { static_cast<KeyboardKey>(52), 16637 }, { static_cast<KeyboardKey>(52), 16773 }, { static_cast<KeyboardKey>(52), 16909 }, { static_cast<KeyboardKey>(49), 17182 }, { static_cast<KeyboardKey>(49), 17318 }, { static_cast<KeyboardKey>(49), 17455 }, { static_cast<KeyboardKey>(50), 17727 }, { static_cast<KeyboardKey>(50), 17864 }, { static_cast<KeyboardKey>(50), 18000 }, { static_cast<KeyboardKey>(51), 18273 }, { static_cast<KeyboardKey>(51), 18409 }, { static_cast<KeyboardKey>(51), 18545 }, { static_cast<KeyboardKey>(52), 18818 }, { static_cast<KeyboardKey>(52), 18955 }, { static_cast<KeyboardKey>(52), 19091 }, { static_cast<KeyboardKey>(51), 19363 }, { static_cast<KeyboardKey>(51), 19500 }, { static_cast<KeyboardKey>(51), 19636 }, { static_cast<KeyboardKey>(52), 19908 }, { static_cast<KeyboardKey>(52), 20044 }, { static_cast<KeyboardKey>(52), 20181 }, { static_cast<KeyboardKey>(51), 20454 }, { static_cast<KeyboardKey>(51), 20591 }, { static_cast<KeyboardKey>(51), 20727 }, { static_cast<KeyboardKey>(52), 20999 }, { static_cast<KeyboardKey>(52), 21272 }, { static_cast<KeyboardKey>(52), 21545 }
};

inline Pick* track;
inline size_t trackSize;

// UI
inline constexpr float SCREEN_SCALE_DIVISOR = 700.0f;
inline float unscaledKeySize = 80.0f;
inline float bridgeOffset = 0.9f;
inline float stringWidth = 3.0f;
inline float barsDistance = 517.0f / 2.0f; // ms
inline float barsWidth = 2.0f;

inline Vector2 screenSize;
inline float screenScale;
inline float keySize;

// Text
inline Font defaultFont;

struct Text {
    std::string str;
    Color color = WHITE;

    Font* font = &defaultFont;
    float size = 32.0f;
    float spacing = 2.0f;

    Vector2 position = { 0.5f, 0.5f };
};

Text menuText = {
    "Press Enter to Start",
    WHITE,
    &defaultFont,
    40.0f,
    4.0f,
    { 0.5f, 0.85f }
};

Text endSubtitle = {
    "Press Enter to Restart",
    WHITE,
    &defaultFont,
    40.0f,
    4.0f,
    { 0.5f, 0.85f }
};

// Textures
inline Texture2D key1Texture, key2Texture, key3Texture, key4Texture;
inline Texture2D logotypeTexture;

// Sounds
inline Sound key1Sound, key2Sound, key3Sound, key4Sound, keyMissSound;

// Program State
inline enum ProgramState {
    menuState,
    playingState,
    endState
} programState = menuState;

// track.h
inline void loadTrack();
inline void unloadTrack();
inline long long getStrokeOffset(unsigned int key, long long ms);
inline void registerKeyPress(unsigned int key);
inline void checkForLateKeys();

// graphics.h
inline void drawText(const Text& text);
inline void InitGraphics();
inline void drawMenu();
inline void drawScore();
inline void drawFretboard();
inline void drawKeys();
inline void drawEndScreen();
inline void drawFeedback();

// assets.h
void loadImages();
void unloadImages();
void drawTexture(const Texture2D& texture, Vector2 pos, float size);
void drawTexture(const Texture2D& texture, Vector2 pos, Vector2 size);
void loadSounds();
void unloadSounds();
void play(const Sound& sound);
void stop(const Sound& sound);
void loadFonts();
void unloadFonts();

// Utility
inline long long dtmsSince(const std::chrono::time_point<std::chrono::steady_clock> t)
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t).count();
}

#endif // GLOBALS_H
