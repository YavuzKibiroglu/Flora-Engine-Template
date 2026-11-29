#ifndef WINDOW_XBOX_HPP
#define WINDOW_XBOX_HPP

#include "PAL/Window/FloraWindow.h"
#include <ppltasks.h>

class Window_Xbox : public FloraWindow {
public:

	Window_Xbox(unsigned int width, unsigned int height) {
		FloraWindow::scrWidth = width;
		FloraWindow::scrHeight = height;
	}

	~Window_Xbox() override = default;

	bool Initialize() override {
		Windows::ApplicationModel::Core::CoreApplication::Suspending +=
			ref new Windows::Foundation::EventHandler<Windows::ApplicationModel::SuspendingEventArgs^>([this](Platform::Object^ sender, Windows::ApplicationModel::SuspendingEventArgs^ args) {
				this->OnSuspending(sender, args);
			});

		Windows::ApplicationModel::Core::CoreApplication::Resuming +=
			ref new Windows::Foundation::EventHandler<Platform::Object^>([this](Platform::Object^ sender, Platform::Object^ args) {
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
	}

	void cleanup() override {
	}

	void setWindowColor(float r, float g, float b, float a) override {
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

	void setCoreWindow(Windows::UI::Core::CoreWindow^ window) {
		m_CoreWindow = window;
	}

	Windows::UI::Core::CoreWindow^ getCoreWindow() {
		return m_CoreWindow.Get();
	}

private:

	bool m_WindowVisible = true;
	bool m_WindowClosed = false;

	Platform::Agile<Windows::UI::Core::CoreWindow> m_CoreWindow;
	
	void OnSuspending(Platform::Object^ sender, Windows::ApplicationModel::SuspendingEventArgs^ args) {
		Windows::ApplicationModel::SuspendingDeferral^ deferral = args->SuspendingOperation->GetDeferral();

		concurrency::create_task([this, deferral]() {
			//here comes the saving of the game state and other stuff
			deferral->Complete();
		});
	}

	void OnResuming(Platform::Object^ sender, Platform::Object^ args) {
		//here comes the code to restore the game state and other stuff
	}

	void SetWindow(Windows::UI::Core::CoreWindow^ window) {
		window->Closed +=
			ref new Windows::Foundation::TypedEventHandler<Windows::UI::Core::CoreWindow^, Windows::UI::Core::CoreWindowEventArgs^>([this](Windows::UI::Core::CoreWindow^ sender, Windows::UI::Core::CoreWindowEventArgs^ args) {
				this->OnWindowClosed(sender, args);
			});

		window->VisibilityChanged +=
			ref new Windows::Foundation::TypedEventHandler<Windows::UI::Core::CoreWindow^, Windows::UI::Core::VisibilityChangedEventArgs^>([this](Windows::UI::Core::CoreWindow^ sender, Windows::UI::Core::VisibilityChangedEventArgs^ args) {
				this->OnVisibilityChanged(sender, args);
			});
	}

	void OnWindowClosed(Windows::UI::Core::CoreWindow^ sender, Windows::UI::Core::CoreWindowEventArgs^ args) {
		m_WindowClosed = true;
	}

	void OnVisibilityChanged(Windows::UI::Core::CoreWindow^ sender, Windows::UI::Core::VisibilityChangedEventArgs^ args) {
		m_WindowVisible = args->Visible;
	}
};

#endif // !WINDOW_XBOX_HPP

