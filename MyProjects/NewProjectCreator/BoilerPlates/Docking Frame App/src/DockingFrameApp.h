/////////////////////////////
// DockingFrameApp.h
//

#pragma once

#include "Mainfrm.h"

///////////////////////////////////////////////////////////////
// CDockingFrameApp manages the application. It initializes the
// Win32++ framework when it is constructed, and creates the
// main frame window when it runs.
class CDockingFrameApp : public CWinApp
{
public:
    CDockingFrameApp() = default;
    virtual ~CDockingFrameApp() override = default;

protected:
    virtual BOOL InitInstance() override;

private:
    CDockingFrameApp(const CDockingFrameApp&) = delete;
    CDockingFrameApp& operator=(const CDockingFrameApp&) = delete;

    CMainFrame m_frame;
};

