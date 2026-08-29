#ifndef FLORAWINDOW_H
#define FLORAWINDOW_H

#include <iostream>

class FloraWindow {
	
public:
	virtual ~FloraWindow() = default;

	virtual bool Initialize() = 0;
	virtual void update() = 0;
	virtual void cleanup() = 0;


	virtual bool shouldCloseWindow() = 0;
	virtual void setShouldCloseWindow(bool shouldClose) = 0;

	

	virtual void setWindowColor(float r, float g, float b, float a) = 0;


	unsigned int getWidth() { return scrWidth; }
	unsigned int getHeight() { return scrHeight; }

	static FloraWindow* createWindow(unsigned int width,unsigned int height);

protected:
	static  unsigned int scrWidth;
	static  unsigned int scrHeight;

	float bg[4] = {1.0f,1.0f,1.0f,1.0f};

};

#endif // !FLORAWINDOW_H
