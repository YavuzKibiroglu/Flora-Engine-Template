#ifndef APP_H
#define APP_H

#include "pch.h"
#include "XboxMain.h"
#include "PAL/Window/FloraWindowFactory.hpp"
#include "PAL/IO/FloraInputFactory.hpp"
#include "Window_Xbox.hpp"
#include "Input_Xbox.hpp"


ref class App sealed : public Windows::ApplicationModel::Core::IFrameworkView
{
public:
	App();

	//IFrameworkView Functions
	virtual void Initialize(Windows::ApplicationModel::Core::CoreApplicationView^ applicationView);
	virtual void SetWindow(Windows::UI::Core::CoreWindow^ window);
	virtual void Load(Platform::String^ entryPoint);
	virtual void Run();
	virtual void Uninitialize();


protected:
	void OnActivated(Windows::ApplicationModel::Core::CoreApplicationView^ applicationView, Windows::ApplicationModel::Activation::IActivatedEventArgs^ args);
	void OnSuspending(Platform::Object^ sender, Windows::ApplicationModel::SuspendingEventArgs^ args);
	void OnResuming(Platform::Object^ sender, Platform::Object^ args);

	void OnWindowSizeChanged(Windows::UI::Core::CoreWindow^ sender, Windows::UI::Core::WindowSizeChangedEventArgs^ args);
	void OnVisibilityChanged(Windows::UI::Core::CoreWindow^ sender, Windows::UI::Core::VisibilityChangedEventArgs^ args);
	void OnWindowClosed(Windows::UI::Core::CoreWindow^ sender, Windows::UI::Core::CoreWindowEventArgs^ args);



private:
	std::unique_ptr<XboxMain> m_main;
	std::shared_ptr<DX::DeviceResources> m_deviceResources;

	Window_Xbox* m_window;
	Input_Xbox* m_input;
};


ref class ApplicationSource sealed : Windows::ApplicationModel::Core::IFrameworkViewSource {
public:
	virtual Windows::ApplicationModel::Core::IFrameworkView^ CreateView();
};

#endif // !APP_H

