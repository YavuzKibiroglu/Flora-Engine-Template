#ifndef WINDOW_XBOX_HPP
#define WINDOW_XBOX_HPP

#include "PAL/Window/FloraWindow.h"

using namespace Windows::UI::Core;
using namespace Windows::ApplicationModel::Core;

class Window_Xbox : public FloraWindow {
public:


	



	CoreWindow^ getWindow() {
		return window;
	}

protected:
	CoreWindow^ window;

};

#endif // !WINDOW_XBOX_HPP

