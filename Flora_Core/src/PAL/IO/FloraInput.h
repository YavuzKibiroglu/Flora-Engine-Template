#ifndef FLORA_INPUT_H
#define FLORA_INPUT_H

#include "FloraKeyboard.h"
#include "FloraMouse.h"


class FloraInput {
public:

	FloraInput(FloraKeyboard* keyboard, FloraMouse* mouse = nullptr) : keyboard(keyboard), mouse(mouse) 
	{}

	FloraKeyboard* getKeyboard() const { return keyboard; }
	FloraMouse* getMouse() const { return mouse; }

protected:
	FloraKeyboard* keyboard;
	FloraMouse* mouse;
};

#endif // !FLORA_INPUT_H

