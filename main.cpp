// =============================================================================
// main.cpp
// KEY POINTS:
// 1. Application Entry Point
// 2. Initialises Windows Forms visual styles
// 3. Runs the LoginForm as the startup form
// 4. Sets STA thread model required for UI
// =============================================================================

#include <Windows.h>

// Included modules
#include "Forms/LoginForm.h"
#include "Forms/DashboardForm.h" // Ensures main gets the rest of the includes compiled correctly

using namespace System;
using namespace System::Windows::Forms;
using namespace CarRentalSystem::Forms;

[STAThread]
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    // Enable visual themes (Windows 10/11 look instead of Windows 95 fallback)
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    // Initialise and start the main loop on the Login form
    LoginForm^ mainForm = gcnew LoginForm();
    
    // Application::Run blocks until mainForm is closed permanently
    Application::Run(mainForm);
    
    return 0;
}
