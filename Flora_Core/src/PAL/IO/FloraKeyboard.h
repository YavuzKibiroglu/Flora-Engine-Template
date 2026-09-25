#ifndef FLORA_KEYBOARD_H
#define FLORA_KEYBOARD_H

#include "FloraKey.h"

class FloraKeyboard {
public:
	virtual ~FloraKeyboard() = default;

	virtual void initialize() = 0;

	virtual bool key(FloraKey key) = 0;
	virtual bool keyChanged(FloraKey key) = 0;
	virtual bool keyWentUp(FloraKey key) = 0;
	virtual bool keyWentDown(FloraKey key) = 0;

protected:
	static bool keys[static_cast<int>(FloraKey::COUNT)];
	static bool keysChanged[static_cast<int>(FloraKey::COUNT)];
};

#endif // !FLORA_KEYBOARD_H

