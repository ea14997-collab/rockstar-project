#ifndef TRACK_H
#define TRACK_H

#include "globals.h"

#include <cmath>    

inline void loadTrack()
{
    trackSize = track1Size;
    track = new Pick[trackSize];
    for (int i = 0; i < trackSize; i++) {
        track[i] = track1[i];
    }
}

inline void unloadTrack()
{
    delete[] track;
}

inline long long getStrokeOffset(unsigned int key, long long ms)
{
    for (size_t i = 0; i < trackSize; i++) {
        if (track[i].type == key) {
            const long long diff = std::abs(ms - track[i].timestamp);
            if (diff < reactionEpsilon + forgivenessEpsilon) {
                track[i].type = KEY_NULL;
                return diff;
            }
        }
    }
    return -1;
}

inline void registerKeyPress(unsigned int key)
{
    const long long diff = getStrokeOffset(key, dtmsSince(startTime));
    if (diff >= 0 ) {
        switch (key) {
        // TODO
        case KEY_ONE:
            play(key1Sound);
            break;
        case KEY_TWO:
            play(key2Sound);
            break;
        case KEY_THREE:
            play(key3Sound);
            break;
        case KEY_FOUR:
            play(key4Sound);
            break;
        default:
            break;
        }
        // TODO
        combo++;
        if (combo > maxCombo)
            maxCombo = combo;

        if (diff <= 50) {
            lastGradeText = "Perfect!";
            lastGradeColor = GREEN;
            perfectCount++;
            score += 150 + combo * 10;
        } else if (diff <= 110) {
            lastGradeText = "Good";
            lastGradeColor = YELLOW;
            goodCount++;
            score += 100 + combo * 10;
        } else {
            lastGradeText = "Bad";
            lastGradeColor = ORANGE;
            badCount++;
            score += 50 + combo * 10;
        }
        lastGradeTime = std::chrono::steady_clock::now();
    } else {
        // TODO
        play(keyMissSound);
        combo = 0;
        misses++;
        lastGradeText = "Miss";
        lastGradeColor = RED;
        lastGradeTime = std::chrono::steady_clock::now();
    }
}

inline void checkForLateKeys()
{
    const long long ms = dtmsSince(startTime);
    for (int i = 0; i < trackSize; i++) {
        if (track[i].type != KEY_NULL && ms > track[i].timestamp) {
            if (ms - track[i].timestamp > reactionEpsilon + forgivenessEpsilon) {
                track[i].type = KEY_NULL;
                // TODO
                play(keyMissSound);
                combo = 0;
                misses++;
                lastGradeText = "Miss";
                lastGradeColor = RED;
                lastGradeTime = std::chrono::steady_clock::now();
            }
        }
    }
}

#endif // TRACK_H
