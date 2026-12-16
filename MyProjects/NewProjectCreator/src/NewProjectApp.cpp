/////////////////////////////
// NewProjectApp.cpp
//

#include "pch.h"
#include "NewProjectApp.h"
#include "resource.h"


//////////////////////////////////
// CNewProjectApp function definitions
//

// Constructor.
CNewProjectApp::CNewProjectApp() : m_myDialog(IDD_DIALOG1)
{
}

// Called when the application starts.
BOOL CNewProjectApp::InitInstance()
{
    // Display the modal dialog.
    m_myDialog.DoModal();   // throws a CWinException on failure.

    return TRUE;
}

