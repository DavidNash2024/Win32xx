/////////////////////////////
// DockingFrameApp.cpp
//

#include "pch.h"
#include "DockingFrameApp.h"

////////////////////////////////////////
// CDockingFrameApp function definitions
//

// Called when the application starts.
BOOL CDockingFrameApp::InitInstance()
{
    // Create the frame window.
    m_frame.Create();   // throws a CWinException on failure

    return TRUE;
}

