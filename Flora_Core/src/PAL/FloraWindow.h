#ifndef FLORAWINDOW_H
#define FLORAWINDOW_H

#include <iostream>

class FloraWindow {
	
public:
	virtual ~FloraWindow() = default;

	virtual bool Initialize(unsigned int width, unsigned int height) = 0;
	virtual void update() = 0;
	virtual void cleanup() = 0;


	virtual bool shouldClose() = 0;
	virtual void setShouldClose(bool shouldClose) = 0;



	virtual void setWindowColor(float r, float g, float b, float a) = 0;


	unsigned int getWidth() { return scrWidth; }
	unsigned int getHeight() { return scrHeight; }

protected:
	static unsigned int scrWidth;
	static unsigned int scrHeight;

	float bg[4];

};

#endif // !FLORAWINDOW_H
