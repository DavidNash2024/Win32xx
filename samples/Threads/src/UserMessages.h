/////////////////////////////
// UserMessages.h
//

#pragma once

// User defined messages used in this application.
constexpr UINT UWM_TESTWINDOWCREATED = WM_APP + 1;    // the message sent when window is created.
constexpr UINT UWM_TESTMESSAGE       = WM_APP + 2;    // the test message.
constexpr UINT UWM_CLOSETHREAD       = WM_APP + 3;    // close the thread specified as wparam,
constexpr UINT UWM_APPENDTEXT        = WM_APP + 4;    // append text to main window. wparam is CString pointer.

