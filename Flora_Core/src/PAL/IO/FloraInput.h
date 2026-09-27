#ifndef FLORA_INPUT_H
#define FLORA_INPUT_H

#include "FloraKeyboard.h"
#include "FloraMouse.h"
#include "FloraGamepad.h"


class FloraInput {
public:

	FloraInput(FloraKeyboard* keyboard, FloraMouse* mouse, FloraGamepad* gamepad) : keyboard(keyboard), mouse(mouse),gamepad(gamepad)
	{}

	FloraKeyboard* getKeyboard() const { return keyboard; }
	FloraMouse* getMouse() const { return mouse; }
	FloraGamepad* getGamepad() const { return gamepad; }

protected:
	FloraKeyboard* keyboard;
	FloraMouse* mouse;
	FloraGamepad* gamepad;
};

#endif // !FLORA_INPUT_H

