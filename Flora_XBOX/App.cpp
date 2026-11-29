#include "pch.h"
#include "App.h"
#include <ppltasks.h>

using namespace concurrency;
using namespace Windows::ApplicationModel;
using namespace Windows::ApplicationModel::Core;
using namespace Windows::ApplicationModel::Activation;
using namespace Windows::UI::Core;
using namespace Windows::UI::Input;
using namespace Windows::System;
using namespace Windows::Foundation;
using namespace Windows::Graphics::Display;


[Platform::MTAThread]
int main(Platform::Array<Platform::String^>^) {
	auto applicationSource = ref new ApplicationSource();
	CoreApplication::Run(applicationSource);
	return 0;
}


Windows::ApplicationModel::Core::IFrameworkView^ ApplicationSource::CreateView()
{
	return ref new App();
}

App::App()
{
	m_window = new Window_Xbox(1280, 720);
	m_window->setWindowColor(0.0f, 0.0f, 0.0f, 1.0f);
	m_window->setWindowClosed(false);
	m_window->setWindowVisible(true);

	m_input = new Input_Xbox(new Keyboard_Xbox(),
		new Mouse_Xbox(),
		new Gamepad_Xbox(1));
}

void App::Initialize(Windows::ApplicationModel::Core::CoreApplicationView^ applicationView)
{
	applicationView->Activated +=
		ref new TypedEventHandler<CoreApplicationView^, IActivatedEventArgs^>(this, &App::OnActivated);

	CoreApplication::Suspending +=
		ref new EventHandler<SuspendingEventArgs^>(this, &App::OnSuspending);

	CoreApplication::Resuming +=
		ref new EventHandler<Platform::Object^>(this, &App::OnResuming);

	m_deviceResources = std::make_shared<DX::DeviceResources>();

}

void App::SetWindow(Windows::UI::Core::CoreWindow^ window)
{
	m_window->setCoreWindow(window);

	m_input->setupInput(window);

	//window->PointerCursor = nullptr;

	window->Closed +=
		ref new TypedEventHandler<CoreWindow^, CoreWindowEventArgs^>(this, &App::OnWindowClosed);

	window->VisibilityChanged +=
		ref new TypedEventHandler<CoreWindow^,VisibilityChangedEventArgs^>(this, &App::OnVisibilityChanged);

	window->SizeChanged +=
		ref new TypedEventHandler<CoreWindow^, WindowSizeChangedEventArgs^>(this, &App::OnWindowSizeChanged);

	m_deviceResources->SetWindow(window);

	auto outputSize = m_deviceResources->GetOutputSize();
	m_window->setWindowSize(
		static_cast<unsigned int>(outputSize.Width),
		static_cast<unsigned int>(outputSize.Height)
	);
}

void App::Load(Platform::String^ entryPoint)
{
	if (m_main == nullptr) {
		m_main = std::unique_ptr<XboxMain>(new XboxMain(m_deviceResources, m_input,m_window));
		m_main->changeBackgroundColor(m_window->getWindowColor()[0], 
			m_window->getWindowColor()[1], 
			m_window->getWindowColor()[2], 
			m_window->getWindowColor()[3]);
	}
}

void App::Run()
{
	while (!m_window->isWindowClosed()) {
		if (m_window->isWindowVisible()) {

			m_window->getCoreWindow()->GetForCurrentThread()->Dispatcher->ProcessEvents(CoreProcessEventsOption::ProcessAllIfPresent);

			m_main->update();

			if (m_main->Render()) {
				m_deviceResources->Present();
			}

		}
		else {
			m_window->getCoreWindow()->GetForCurrentThread()->Dispatcher->ProcessEvents(CoreProcessEventsOption::ProcessOneAndAllPending);
		}
	}
}

void App::Uninitialize()
{
	
}

void App::OnActivated(Windows::ApplicationModel::Core::CoreApplicationView^ applicationView, Windows::ApplicationModel::Activation::IActivatedEventArgs^ args)
{
	CoreWindow::GetForCurrentThread()->Activate();
}

void App::OnSuspending(Platform::Object^ sender, Windows::ApplicationModel::SuspendingEventArgs^ args)
{
	SuspendingDeferral^ deferral = args->SuspendingOperation->GetDeferral();

	create_task([this, deferral]()
		{
			deferral->Complete();
		});
}

void App::OnResuming(Platform::Object^ sender, Platform::Object^ args)
{
}


void App::OnWindowSizeChanged(Windows::UI::Core::CoreWindow^ sender, Windows::UI::Core::WindowSizeChangedEventArgs^ args)
{
	m_deviceResources->SetLogicalSize(Size(sender->Bounds.Width, sender->Bounds.Height));

	auto outputSize = m_deviceResources->GetOutputSize();
	m_window->setWindowSize(
		static_cast<unsigned int>(outputSize.Width),
		static_cast<unsigned int>(outputSize.Height)
	);
}

//delete this
void App::OnVisibilityChanged(Windows::UI::Core::CoreWindow^ sender, Windows::UI::Core::VisibilityChangedEventArgs^ args)
{
	m_window->setWindowVisible(args->Visible);
}

//delete this
void App::OnWindowClosed(Windows::UI::Core::CoreWindow^ sender, Windows::UI::Core::CoreWindowEventArgs^ args)
{
	m_window->setWindowClosed(true);
}

