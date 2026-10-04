#ifndef MOUSE_XBOX_HPP
#define MOUSE_XBOX_HPP

#include <windows.ui.core.h>
#include "PAL/IO/FloraMouse.h"

class Mouse_Xbox : public FloraMouse {

public:
	static void processMouseButton(Windows::UI::Input::PointerUpdateKind kind) {
		using namespace Windows::UI::Input;

		FloraMouseButton button = FloraMouseButton::COUNT;
		bool isDown = false;

        switch (kind) {
        case PointerUpdateKind::LeftButtonPressed:    button = FloraMouseButton::LEFT; isDown = true; break;
        case PointerUpdateKind::LeftButtonReleased:   button = FloraMouseButton::LEFT; isDown = false; break;
        case PointerUpdateKind::RightButtonPressed:   button = FloraMouseButton::RIGHT; isDown = true; break;
        case PointerUpdateKind::RightButtonReleased:  button = FloraMouseButton::RIGHT; isDown = false; break;
        case PointerUpdateKind::MiddleButtonPressed:  button = FloraMouseButton::MIDDLE; isDown = true; break;
        case PointerUpdateKind::MiddleButtonReleased: button = FloraMouseButton::MIDDLE; isDown = false; break;
        default: return; 
        }

        if (button != FloraMouseButton::COUNT) {
            unsigned int index = static_cast<unsigned int>(button);

            if (isDown) {
                if (!buttons[index]) {
                    buttons[index] = true;
                }
            }
            else {
                buttons[index] = false;
            }

            buttonsChanged[index] = true;
        }
	}

    //Absolute Screen Coordinates, ui menu etc..
    static void cursorPosCallback(double _x, double _y) {
        x = _x;
        y = _y;

        if (firstMouse) {
            lastX = x;
            lastY = y;
            firstMouse = false;
        }

        /*dx = x - lastX;
        dy = lastY - y;*/
        lastX = x;
        lastY = y;
    }

    //Raw Mouse Delta, 3d camera or fps or etc..
    static void mouseDeltaCallback(double _dx, double _dy) {
        dx += _dx;
        dy += -_dy;
    }

    static void mouseWheelCallback(double delta, bool isHorizontal) {
        if (isHorizontal) {
            scrollDX = delta / 120.0f;
        }
        else {
            scrollDY = delta / 120.0f;
        }
    }

};

#endif // !MOUSE_XBOX

