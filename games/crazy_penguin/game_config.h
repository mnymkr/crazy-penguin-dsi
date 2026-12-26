// Crazy Penguin Catapult (Digital Chocolate, MIDP-2.0, Nokia FullCanvas, 320x240 build): port settings.
#pragma once
#include <stdint.h>
#include "plat.h"

#define GAME_TITLE     "Crazy Penguin Catapult"
#define GAME_DIR       "crazy_penguin"     // SD folder for saves (/data/crazy_penguin)
#ifndef GAME_CANVAS_W
#define GAME_CANVAS_W  256
#define GAME_CANVAS_H  192
#endif
#define GAME_DISPLAY_H GAME_CANVAS_H
#define GAME_DSI_ONLY  1
#ifndef GAME_DUAL_SCREEN
#define GAME_ON_BOTTOM 1      // one screen: shown on the touch screen (runtime/plat_nds.cpp)
#endif
#define GAME_TOUCH_HOOK 1     // touch.cpp turns taps into the game's keys

#define MUSIC_VOLUME   100
#define TONE_VOLUME    60

static const bool kMusicOn = true;
static const bool kSoundFxOn = true;

// command: 0 = send key code, 1 = left soft key command, 2 = right soft key command
struct JrtKeyMap { uint32_t button; int32_t code; int command; };
static const JrtKeyMap kKeyMap[] = {
#ifdef GAME_SIDEWAYS          // held like a book, the touch screen on the right: the cross is turned with it
    {PK_RIGHT, -1, 0}, {PK_LEFT, -2, 0}, {PK_UP, -3, 0}, {PK_DOWN, -4, 0},
    {PK_X, -5, 0}, {PK_Y, -5, 0}, {PK_L, -5, 0}, {PK_R, -5, 0},
#else
    {PK_UP, -1, 0}, {PK_DOWN, -2, 0}, {PK_LEFT, -3, 0}, {PK_RIGHT, -4, 0},
#endif
    {PK_A, -5, 0},          // select / fire
    {PK_B, '5', 0},         // keypad 5
    {PK_START, -6, 0},      // left soft key
    {PK_SELECT, -7, 0},     // right soft key
};

struct JrtAppProp { const char* key; const char* value; };
static const JrtAppProp kAppProps[] = {
    {"MIDlet-Version", "1.0.7"}, {"MIDlet-Name", "Crazy Penguin"}, {"MIDlet-Vendor", "Digital Chocolate, Inc."},
};
