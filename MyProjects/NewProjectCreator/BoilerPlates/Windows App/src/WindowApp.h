/////////////////////////////
// WindowApp.h
//

#pragma once

#include "View.h"

////////////////////////////////////////////////////////////
// CWindowApp manages the application. It initializes the
// Win32++ framework when it is constructed, and creates the
// main window when it runs.
class CWindowApp : public CWinApp
{
public:
    CWindowApp() = default;
    virtual ~CWindowApp() override = default;

protected:
    virtual BOOL InitInstance() override;

private:
    CWindowApp(const CWindowApp&) = delete;
    CWindowApp& operator=(const CWindowApp&) = delete;

    CView m_view;
};

