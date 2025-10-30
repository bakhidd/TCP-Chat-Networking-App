#include "MyForm.h"
#include <iostream>
#include <string>
#include <Windows.h>

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Net::Sockets;

[STAThreadAttribute]
int main(array<String^>^ args) {
	Application::SetCompatibleTextRenderingDefault(false);
	Application::EnableVisualStyles;
	graphInter::MyForm form;
	Application::Run(% form);
}