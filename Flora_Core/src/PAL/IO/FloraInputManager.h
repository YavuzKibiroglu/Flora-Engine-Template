#ifndef FLORA_INPUT_MANAGER_H
#define FLORA_INPUT_MANAGER_H

#include "FloraKeyboard.h"

class FloraInputManager {
public:
	FloraKeyboard* getKeyboard() { return FKeyboard; }
protected:
	FloraKeyboard* FKeyboard;
};

#endif // !FLORA_INPUT_MANAGER_H

