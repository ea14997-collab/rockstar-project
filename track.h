#ifndef TRACK_H
#define TRACK_H

#include "globals.h"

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

inline bool isValidStroke(unsigned int key, long long ms)
{
    for (int i = 0; i < trackSize; i++) {
        if (track[i].type == key) {
            if (abs(ms - track[i].timestamp) < reactionEpsilon + forgivenessEpsilon) {
                track[i].type = KEY_NULL;
                return true;
            }
        }
    }
    return false;
}

inline void registerKeyPress(unsigned int key)
{
    if (isValidStroke(key, dtmsSince(startTime))) {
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
        score += 100 + combo * 10;
    } else {
        // TODO
        play(keyMissSound);
        combo = 0;
        misses++;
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
            }
        }
    }
}

#endif // TRACK_H
