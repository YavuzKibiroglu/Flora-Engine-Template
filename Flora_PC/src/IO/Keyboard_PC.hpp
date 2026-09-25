#ifndef KEYBOARD_PC
#define KEYBOARD_PC

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <unordered_map>
#include <algorithm>

#include "PAL/IO/FloraKeyboard.h"

using namespace std;

class Keyboard_PC : public FloraKeyboard {
public:

	inline static unordered_map<int, FloraKey> keyMapGLFW = {
		// Alphabet
		{GLFW_KEY_A, FloraKey::A}, {GLFW_KEY_B, FloraKey::B}, {GLFW_KEY_C, FloraKey::C},
		{GLFW_KEY_D, FloraKey::D}, {GLFW_KEY_E, FloraKey::E}, {GLFW_KEY_F, FloraKey::F},
		{GLFW_KEY_G, FloraKey::G}, {GLFW_KEY_H, FloraKey::H}, {GLFW_KEY_I, FloraKey::I},
		{GLFW_KEY_J, FloraKey::J}, {GLFW_KEY_K, FloraKey::K}, {GLFW_KEY_L, FloraKey::L},
		{GLFW_KEY_M, FloraKey::M}, {GLFW_KEY_N, FloraKey::N}, {GLFW_KEY_O, FloraKey::O},
		{GLFW_KEY_P, FloraKey::P}, {GLFW_KEY_Q, FloraKey::Q}, {GLFW_KEY_R, FloraKey::R},
		{GLFW_KEY_S, FloraKey::S}, {GLFW_KEY_T, FloraKey::T}, {GLFW_KEY_U, FloraKey::U},
		{GLFW_KEY_V, FloraKey::V}, {GLFW_KEY_W, FloraKey::W}, {GLFW_KEY_X, FloraKey::X},
		{GLFW_KEY_Y, FloraKey::Y}, {GLFW_KEY_Z, FloraKey::Z},

		// Numbers (Top Row)
		{GLFW_KEY_0, FloraKey::Num0}, {GLFW_KEY_1, FloraKey::Num1}, {GLFW_KEY_2, FloraKey::Num2},
		{GLFW_KEY_3, FloraKey::Num3}, {GLFW_KEY_4, FloraKey::Num4}, {GLFW_KEY_5, FloraKey::Num5},
		{GLFW_KEY_6, FloraKey::Num6}, {GLFW_KEY_7, FloraKey::Num7}, {GLFW_KEY_8, FloraKey::Num8},
		{GLFW_KEY_9, FloraKey::Num9},

		// Numpad
		{GLFW_KEY_KP_0, FloraKey::Numpad0}, {GLFW_KEY_KP_1, FloraKey::Numpad1}, {GLFW_KEY_KP_2, FloraKey::Numpad2},
		{GLFW_KEY_KP_3, FloraKey::Numpad3}, {GLFW_KEY_KP_4, FloraKey::Numpad4}, {GLFW_KEY_KP_5, FloraKey::Numpad5},
		{GLFW_KEY_KP_6, FloraKey::Numpad6}, {GLFW_KEY_KP_7, FloraKey::Numpad7}, {GLFW_KEY_KP_8, FloraKey::Numpad8},
		{GLFW_KEY_KP_9, FloraKey::Numpad9},

		// Navigation & Control
		{GLFW_KEY_ESCAPE, FloraKey::Escape}, {GLFW_KEY_ENTER, FloraKey::Enter},
		{GLFW_KEY_SPACE, FloraKey::Space}, {GLFW_KEY_BACKSPACE, FloraKey::Backspace},
		{GLFW_KEY_TAB, FloraKey::Tab},
		{GLFW_KEY_UP, FloraKey::Up}, {GLFW_KEY_DOWN, FloraKey::Down},
		{GLFW_KEY_LEFT, FloraKey::Left}, {GLFW_KEY_RIGHT, FloraKey::Right},

		// Modifiers (Mapping both Left and Right to a single FloraKey for simplicity)
		{GLFW_KEY_LEFT_SHIFT, FloraKey::Shift}, {GLFW_KEY_RIGHT_SHIFT, FloraKey::Shift},
		{GLFW_KEY_LEFT_CONTROL, FloraKey::Control}, {GLFW_KEY_RIGHT_CONTROL, FloraKey::Control},
		{GLFW_KEY_LEFT_ALT, FloraKey::Alt}, {GLFW_KEY_RIGHT_ALT, FloraKey::Alt},

		// Function Keys
		{GLFW_KEY_F1, FloraKey::F1}, {GLFW_KEY_F2, FloraKey::F2}, {GLFW_KEY_F3, FloraKey::F3},
		{GLFW_KEY_F4, FloraKey::F4}, {GLFW_KEY_F5, FloraKey::F5}, {GLFW_KEY_F6, FloraKey::F6},
		{GLFW_KEY_F7, FloraKey::F7}, {GLFW_KEY_F8, FloraKey::F8}, {GLFW_KEY_F9, FloraKey::F9},
		{GLFW_KEY_F10, FloraKey::F10}, {GLFW_KEY_F11, FloraKey::F11}, {GLFW_KEY_F12, FloraKey::F12},

		{GLFW_KEY_UNKNOWN, FloraKey::UNKNOWN}
	};

	void initialize() override {

		fill(begin(FloraKeyboard::keys), end(FloraKeyboard::keys), false);
		fill(begin(FloraKeyboard::keysChanged), end(FloraKeyboard::keysChanged), false);
	}

	static void keyCallBack(GLFWwindow* window, int key, int scancode, int action, int mods) {
		auto it = keyMapGLFW.find(key);
		FloraKey currentKey = (it != keyMapGLFW.end()) ? it->second : FloraKey::UNKNOWN;

		unsigned int keyIndex = static_cast<unsigned int>(currentKey);

		if (currentKey != FloraKey::UNKNOWN) {
			if (action != GLFW_RELEASE) {
				if (!FloraKeyboard::keys[keyIndex]) {
					FloraKeyboard::keys[keyIndex] = true;
				}
			}
			else {
				FloraKeyboard::keys[keyIndex] = false;
			}
			FloraKeyboard::keysChanged[keyIndex] = action != GLFW_REPEAT;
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


#endif // !KEYBOARD_PC

