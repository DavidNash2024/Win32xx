/////////////////////////////
// WindowApp.cpp
//

#include "WindowApp.h"

///////////////////////////////////
// CWindowApp function definitions.
//

// This function is called automatically when the application starts.
BOOL CWindowApp::InitInstance()
{
    // Create the Window
    m_view.Create();

    return TRUE;
}
