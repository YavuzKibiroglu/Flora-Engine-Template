#ifndef XBOXMAIN_H
#define XBOXMAIN_H

#include "pch.h"
#include "DeviceResources.h"
#include <iostream>

class XboxMain : public DX::IDeviceNotify {

public:
	XboxMain(const std::shared_ptr<DX::DeviceResources>& deviceResources);
	~XboxMain();


	virtual void OnDeviceLost();
	virtual void OnDeviceRestored();


	void update();
	bool Render();

private:
	std::shared_ptr<DX::DeviceResources> m_deviceResources;

};

#endif // !XBOXMAIN_H
