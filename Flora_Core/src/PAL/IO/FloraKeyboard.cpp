#include "FloraKeyboard.h"

bool FloraKeyboard::keys[static_cast<int>(FloraKey::COUNT)] = { false };
bool FloraKeyboard::keysChanged[static_cast<int>(FloraKey::COUNT)] = { false };