#ifndef XBOXMAIN_H
#define XBOXMAIN_H

#include "pch.h"
#include "DeviceResources.h"
#include <iostream>

class Input_Xbox;
class Window_Xbox;

class XboxMain : public DX::IDeviceNotify {

public:
	XboxMain(const std::shared_ptr<DX::DeviceResources>& deviceResources,
		Input_Xbox* input,
		Window_Xbox* window);
	~XboxMain();


	virtual void OnDeviceLost();
	virtual void OnDeviceRestored();

	void changeBackgroundColor(float r, float g, float b, float a);
	void update();
	bool Render();

private:
	std::shared_ptr<DX::DeviceResources> m_deviceResources;
	Input_Xbox* m_input;
	Window_Xbox* m_window;

	float bg[4];

};

#endif // !XBOXMAIN_H
