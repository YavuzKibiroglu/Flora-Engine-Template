#ifndef FLORAWINDOW_H
#define FLORAWINDOW_H

#include <iostream>

class FloraWindow {
	
public:
	virtual ~FloraWindow() = default;

	virtual bool Initialize() = 0;
	virtual void update() = 0;
	virtual void cleanup() = 0;


	//virtual bool shouldCloseWindow() = 0;
	//virtual void setShouldCloseWindow(bool shouldClose) = 0;

	virtual bool isWindowClosed() = 0;

	

	virtual void setWindowColor(float r, float g, float b, float a) = 0;
	float* getWindowColor() { return bg; }

	void setWindowSize(unsigned int width, unsigned int height) {
		scrWidth = width;
		scrHeight = height;
	}

	unsigned int getWidth() { return scrWidth; }
	unsigned int getHeight() { return scrHeight; }

protected:
	 static unsigned int scrWidth;
	 static unsigned int scrHeight;

	//bool m_WindowVisible = true;
	//bool m_WindowClosed = false;

	float bg[4] = {1.0f,1.0f,1.0f,1.0f};

};

#endif // !FLORAWINDOW_H
