#ifndef FLORA_INPUT_H
#define FLORA_INPUT_H

#include "FloraKeyboard.h"


class FloraInput {
public:

	FloraInput(FloraKeyboard* keyboard) : keyboard(keyboard) 
	{}

	FloraKeyboard* getKeyboard() const { return keyboard; }

protected:
	FloraKeyboard* keyboard;
};

#endif // !FLORA_INPUT_H

