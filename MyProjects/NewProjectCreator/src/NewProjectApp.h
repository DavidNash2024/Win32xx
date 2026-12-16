/////////////////////////////
// NewProjectApp.h
//

#pragma once

#include "MainDialog.h"

/////////////////////////////////////////////////////////////////////
// CNewProjectApp manages the application. It initializes the Win32++
// framework when it is constructed, and creates the main dialog
// when it runs.
//
class CNewProjectApp : public CWinApp
{
public:
    CNewProjectApp();
    virtual ~CNewProjectApp() override = default;

protected:
    virtual BOOL InitInstance() override;

private:
    CNewProjectApp(const CNewProjectApp&) = delete;
    CNewProjectApp& operator=(const CNewProjectApp&) = delete;

    CMainDialog m_myDialog;
};

