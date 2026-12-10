// Entry point of the Windows Forms version of SD1 (Linker > System > SubSystem = Windows,
// Linker > Advanced > Entry Point = main).
#include "MainForm.h"

using namespace System;
using namespace System::Windows::Forms;

[STAThreadAttribute]
int main(array<String^>^ args)
{
	Application::EnableVisualStyles();
	Application::SetCompatibleTextRenderingDefault(false);
	Application::Run(gcnew SD1Gui::MainForm());
	return 0;
}
