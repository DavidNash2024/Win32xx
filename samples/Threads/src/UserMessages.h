/////////////////////////////
// UserMessages.h
//

#pragma once

// User defined messages used in this application.
constexpr UINT UWM_TESTMESSAGE   = WM_APP + 1; // the test message.
constexpr UINT UWM_CLOSETHREAD   = WM_APP + 2; // close the thread specified as wparam,
constexpr UINT UWM_APPENDTEXT    = WM_APP + 3; // append text to main window. wparam is CString pointer.

