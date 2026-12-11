#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "globals.h"

inline void drawText(const Text& text)
{
    const Vector2 dimensions = MeasureTextEx(*text.font, text.str.c_str(), text.size * screenScale, text.spacing);

    const Vector2 pos = {
        (text.position.x * screenSize.x) - 0.5f * dimensions.x,
        (text.position.y * screenSize.y) - 0.5f * dimensions.y
    };

    DrawTextEx(*text.font, text.str.c_str(), pos, dimensions.y, text.spacing, text.color);
}

inline void InitGraphics()
{
    screenSize.x = static_cast<float>(GetScreenWidth());
    screenSize.y = static_cast<float>(GetScreenHeight());
    screenScale = std::min(screenSize.x, screenSize.y) / SCREEN_SCALE_DIVISOR;
    keySize = unscaledKeySize * screenScale;
}

inline void drawMenu()
{
    float size = std::min(screenSize.x, screenSize.y);
    Vector2 pos = {
        (screenSize.x - size) * 0.5f,
        (screenSize.y - size) * 0.5f
    };
    drawTexture(logotypeTexture, pos, size);
    drawText(menuText);
}

inline void drawScore()
{
    Text scoreText = {
        "Score: " + std::to_string(score),
        WHITE,
        &defaultFont,
        32.0f,
        3.0f,
        { 0.2f, 0.9f }
    };
    drawText(scoreText);
    Text comboText = {
        "Combo: " + std::to_string(combo),
        WHITE,
        &defaultFont,
        32.0f,
        3.0f,
        { 0.8f, 0.9f }
    };
    drawText(comboText);
}

inline void drawFretboard()
{
    const float xOffset = screenSize.x / 2.0f - 2.0f * keySize;
    const float yLimit = screenSize.y * bridgeOffset;
    //adds
    const float movementSpeed = keySize / static_cast<float>(reactionEpsilon * 2);
    const long long currentTime = dtmsSince(startTime);

    const long long firstBar = (currentTime / static_cast<long long>(barsDistance)) * static_cast<long long>(barsDistance);

    // TODO
    for (long long barTime = firstBar - static_cast<long long>(barsDistance); barTime < currentTime + 3000; barTime += static_cast<long long>(barsDistance)) {
        const float barY = yLimit - static_cast<float>(barTime - currentTime) * movementSpeed;
        if (barY >= 0.0f && barY <= yLimit) {
            DrawLineEx({ xOffset, barY }, { xOffset + 4.0f * keySize, barY }, barsWidth, DARKGRAY);
        }
    }

    for (int i = 0; i < 4; ++i) {
        const float stringX = xOffset + i * keySize + keySize * 0.5f;
        DrawLineEx({ stringX, 0 }, { stringX, yLimit }, stringWidth, WHITE);
    }

    DrawLineEx({ xOffset, yLimit }, { xOffset + 4.0f * keySize, yLimit }, stringWidth, WHITE);
}

inline void drawKeys()
{
    const float xOffset = screenSize.x / 2.0f - 2.0f * keySize;
    const float yLimit = screenSize.y * bridgeOffset;
    const float movementSpeed = keySize / static_cast<float>(reactionEpsilon * 2);
    const long long currentTime = dtmsSince(startTime);

    for (int i = trackSize - 1; i >= 0; i--) {
        const KeyboardKey type = track[i].type;

        // TODO
        if (type == KEY_NULL)
            continue;

        const float y = yLimit - static_cast<float>(track[i].timestamp - currentTime) * movementSpeed - keySize * 0.5f;
        if (y < -keySize || y > screenSize.y)
            continue;

        const float x = xOffset + (type - KEY_ONE) * keySize;
        switch (type) {
        case KEY_ONE:
            drawTexture(key1Texture, { x, y }, keySize);
            break;
        case KEY_TWO:
            drawTexture(key2Texture, { x, y }, keySize);
            break;
        case KEY_THREE:
            drawTexture(key3Texture, { x, y }, keySize);
            break;
        case KEY_FOUR:
            drawTexture(key4Texture, { x, y }, keySize);
            break;
        default:
            break;
        }
    }
}

inline void drawEndScreen()
{
    Text resultsText = {
        "Results",
        RED,
        &defaultFont,
        80.0f,
        3.0f,
        { 0.5f, 0.2f }
    };
    drawText(resultsText);
    Text scoreText = {
        "Score: " + std::to_string(score),
        WHITE,
        &defaultFont,
        40.0f,
        3.0f,
        { 0.5f, 0.4f }
    };
    drawText(scoreText);

    // TODO
    Text maxComboText = {
        "Max Combo: " + std::to_string(maxCombo),
        WHITE,
        &defaultFont,
        36.0f,
        3.0f,
        { 0.5f, 0.52f }
    };
    drawText(maxComboText);

    Text missesText = {
        "Misses: " + std::to_string(misses),
        WHITE,
        &defaultFont,
        36.0f,
        3.0f,
        { 0.5f, 0.64f }
    };
    drawText(missesText);

    drawText(endSubtitle);
}

#endif // GRAPHICS_H
