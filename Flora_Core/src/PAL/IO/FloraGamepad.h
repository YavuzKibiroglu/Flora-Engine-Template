#ifndef FLORA_GAMEPAD_H
#define FLORA_GAMEPAD_H

class FloraGamepad {

public:

	virtual void update() = 0;
	virtual float buttonState(int button) = 0;
	virtual float axisState(int axis) = 0;
	

	unsigned int getButtonCount();
	unsigned int getAxesCount();
	const char* getName();
	bool getIsPresent();
	static unsigned int getId(int i);

protected:

	unsigned int id;
	
	const char* name;

	bool present;

	 int axisCount;
	 int buttonCount;
};

#endif // !FLORA_GAMEPAD_H


