#ifndef WINDOW_XBOX_HPP
#define WINDOW_XBOX_HPP

#include "pch.h"
#include "PAL/Window/FloraWindow.h"
#include <ppltasks.h>

using namespace concurrency;
using namespace Windows::UI::Core;
using namespace Windows::ApplicationModel;
using namespace Windows::ApplicationModel::Core;
using namespace Windows::Foundation;

class Window_Xbox : public FloraWindow {
public:

	Window_Xbox(unsigned int width, unsigned int height) {
		FloraWindow::scrWidth = width;
		FloraWindow::scrHeight = height;
	}

	~Window_Xbox() override = default;

	bool Initialize() override {
		CoreApplication::Suspending +=
			ref new EventHandler<SuspendingEventArgs^>([this](Platform::Object^ sender, SuspendingEventArgs^ args) {
				this->OnSuspending(sender, args);
			});

		CoreApplication::Resuming +=
			ref new EventHandler<Platform::Object^>([this](Platform::Object^ sender, Platform::Object^ args) {
			this->OnResuming(sender, args);
				});

		return true;
	}

	bool isWindowClosed() override {
		return m_WindowClosed;
	}

	bool isWindowVisible() {
		return m_WindowVisible;
	}

	void update() override {
		//CoreWindow^ window = CoreWindow::GetForCurrentThread();
		//SetWindow(window);
	}

	void cleanup() override {
		// Cleanup code if needed
	}

	void  setWindowColor(float r, float g, float b, float a) override {
		bg[0] = r;
		bg[1] = g;
		bg[2] = b;
		bg[3] = a;
	}

	void setWindowClosed(bool closed) {
		m_WindowClosed = closed;
	}

	void setWindowVisible(bool visible) {
		m_WindowVisible = visible;
	}

	void setCoreWindow(CoreWindow^ window) {
		m_CoreWindow = window;
	}

	CoreWindow^ getCoreWindow() {
		return m_CoreWindow;
	}

private:

	bool m_WindowVisible = true;
	bool m_WindowClosed = false;

	CoreWindow^ m_CoreWindow;
	
	void OnSuspending(Platform::Object^ sender, SuspendingEventArgs^ args) {
		SuspendingDeferral^ deferral = args->SuspendingOperation->GetDeferral();

		create_task([this, deferral]() {

			//here comes the saving of the game state and other stuff

			deferral->Complete();
			});
	}

	void OnResuming(Platform::Object^ sender, Platform::Object^ args) {
		//here comes the code to restore the game state and other stuff
	}

	void SetWindow(CoreWindow^ window) {
		window->Closed +=
			ref new TypedEventHandler<CoreWindow^, CoreWindowEventArgs^>([this](CoreWindow^ sender, CoreWindowEventArgs^ args) {
			this->OnWindowClosed(sender, args);
				});

		window->VisibilityChanged +=
			ref new TypedEventHandler<CoreWindow^, VisibilityChangedEventArgs^>([this](CoreWindow^ sender, VisibilityChangedEventArgs^ args) {
			this->OnVisibilityChanged(sender, args);
				});
	}

	void OnWindowClosed(CoreWindow^ sender, CoreWindowEventArgs^ args) {
		m_WindowClosed = true;
	}

	void OnVisibilityChanged(CoreWindow^ sender, VisibilityChangedEventArgs^ args) {
		m_WindowVisible = args->Visible;
	}
};

#endif // !WINDOW_XBOX_HPP

