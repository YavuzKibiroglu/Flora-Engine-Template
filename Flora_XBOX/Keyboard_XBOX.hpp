#ifndef KEYBOARD_XBOX_HPP
#define KEYBOARD_XBOX_HPP

#include <unordered_map>
#include <algorithm>
#include <windows.system.h>

#include "PAL/IO/FloraKeyboard.h"

using namespace std;
using namespace Windows::System;

class Keyboard_Xbox : public FloraKeyboard {
protected:
	static const unordered_map<int, FloraKey> keyMapUWP;
public:
    static FloraKey TranslateVirtualKey(int vKey)
    {
        static const unordered_map<int, FloraKey> keyMapUWP = {
            // Alphabet
            {(int)VirtualKey::A, FloraKey::A}, {(int)VirtualKey::B, FloraKey::B},
            {(int)VirtualKey::C, FloraKey::C}, {(int)VirtualKey::D, FloraKey::D},
            {(int)VirtualKey::E, FloraKey::E}, {(int)VirtualKey::F, FloraKey::F},
            {(int)VirtualKey::G, FloraKey::G}, {(int)VirtualKey::H, FloraKey::H},
            {(int)VirtualKey::I, FloraKey::I}, {(int)VirtualKey::J, FloraKey::J},
            {(int)VirtualKey::K, FloraKey::K}, {(int)VirtualKey::L, FloraKey::L},
            {(int)VirtualKey::M, FloraKey::M}, {(int)VirtualKey::N, FloraKey::N},
            {(int)VirtualKey::O, FloraKey::O}, {(int)VirtualKey::P, FloraKey::P},
            {(int)VirtualKey::Q, FloraKey::Q}, {(int)VirtualKey::R, FloraKey::R},
            {(int)VirtualKey::S, FloraKey::S}, {(int)VirtualKey::T, FloraKey::T},
            {(int)VirtualKey::U, FloraKey::U}, {(int)VirtualKey::V, FloraKey::V},
            {(int)VirtualKey::W, FloraKey::W}, {(int)VirtualKey::X, FloraKey::X},
            {(int)VirtualKey::Y, FloraKey::Y}, {(int)VirtualKey::Z, FloraKey::Z},

            // Numbers (Top Row)
            {(int)VirtualKey::Number0, FloraKey::Num0}, {(int)VirtualKey::Number1, FloraKey::Num1},
            {(int)VirtualKey::Number2, FloraKey::Num2}, {(int)VirtualKey::Number3, FloraKey::Num3},
            {(int)VirtualKey::Number4, FloraKey::Num4}, {(int)VirtualKey::Number5, FloraKey::Num5},
            {(int)VirtualKey::Number6, FloraKey::Num6}, {(int)VirtualKey::Number7, FloraKey::Num7},
            {(int)VirtualKey::Number8, FloraKey::Num8}, {(int)VirtualKey::Number9, FloraKey::Num9},

            // Numpad
            {(int)VirtualKey::NumberPad0, FloraKey::Numpad0}, {(int)VirtualKey::NumberPad1, FloraKey::Numpad1},
            {(int)VirtualKey::NumberPad2, FloraKey::Numpad2}, {(int)VirtualKey::NumberPad3, FloraKey::Numpad3},
            {(int)VirtualKey::NumberPad4, FloraKey::Numpad4}, {(int)VirtualKey::NumberPad5, FloraKey::Numpad5},
            {(int)VirtualKey::NumberPad6, FloraKey::Numpad6}, {(int)VirtualKey::NumberPad7, FloraKey::Numpad7},
            {(int)VirtualKey::NumberPad8, FloraKey::Numpad8}, {(int)VirtualKey::NumberPad9, FloraKey::Numpad9},

            // Navigation & Control
            {(int)VirtualKey::Escape, FloraKey::Escape}, {(int)VirtualKey::Enter, FloraKey::Enter},
            {(int)VirtualKey::Space, FloraKey::Space}, {(int)VirtualKey::Back, FloraKey::Backspace},
            {(int)VirtualKey::Tab, FloraKey::Tab},
            {(int)VirtualKey::Up, FloraKey::Up}, {(int)VirtualKey::Down, FloraKey::Down},
            {(int)VirtualKey::Left, FloraKey::Left}, {(int)VirtualKey::Right, FloraKey::Right},

            // Modifiers
            {(int)VirtualKey::Shift, FloraKey::Shift}, {(int)VirtualKey::LeftShift, FloraKey::Shift}, {(int)VirtualKey::RightShift, FloraKey::Shift},
            {(int)VirtualKey::Control, FloraKey::Control}, {(int)VirtualKey::LeftControl, FloraKey::Control}, {(int)VirtualKey::RightControl, FloraKey::Control},
            {(int)VirtualKey::Menu, FloraKey::Alt}, {(int)VirtualKey::LeftMenu, FloraKey::Alt}, {(int)VirtualKey::RightMenu, FloraKey::Alt}
        };

        auto it = keyMapUWP.find(vKey);
        return (it != keyMapUWP.end()) ? it->second : FloraKey::UNKNOWN;
    }

    void initialize() override {
        fill(begin(FloraKeyboard::keys), end(FloraKeyboard::keys), false);
        fill(begin(FloraKeyboard::keysChanged), end(FloraKeyboard::keysChanged), false);
    }

    static void ProcessKeyEvent(int vKey, bool isDown, bool wasDown) {
        auto it = keyMapUWP.find(vKey);
        FloraKey currentKey = (it != keyMapUWP.end()) ? it->second : FloraKey::UNKNOWN;

        unsigned int keyIndex = static_cast<unsigned int>(currentKey);

        if (currentKey != FloraKey::UNKNOWN) {
            if (isDown) {
                if (!FloraKeyboard::keys[keyIndex]) {
                    FloraKeyboard::keys[keyIndex] = true;
                }
                FloraKeyboard::keysChanged[keyIndex] = !wasDown;
            }
            else {
                FloraKeyboard::keys[keyIndex] = false;
                FloraKeyboard::keysChanged[keyIndex] = true;
            }
        }
    }

    bool key(FloraKey key) override {
        return FloraKeyboard::keys[static_cast<int>(key)];
    }

    bool keyChanged(FloraKey key) override {
        unsigned int keyIndex = static_cast<unsigned int>(key);
        bool ret = FloraKeyboard::keysChanged[keyIndex];
        FloraKeyboard::keysChanged[keyIndex] = false;
        return ret;
    }

    bool keyWentUp(FloraKey key) override {
        unsigned int keyIndex = static_cast<unsigned int>(key);
        return !FloraKeyboard::keys[keyIndex] && keyChanged(key);
    }

    bool keyWentDown(FloraKey key) override {
        unsigned int keyIndex = static_cast<unsigned int>(key);
        return FloraKeyboard::keys[keyIndex] && keyChanged(key);
    }
};

#endif // !KEYBOARD_XBOX_HPP
