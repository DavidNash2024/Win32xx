/////////////////////////////
// UserMessages.h
//

#pragma once

// User defined messages used in this application.
constexpr UINT UWM_HISTORYCHANGED      = WM_APP + 0x0001;
constexpr UINT UWM_NAVIGATIONCOMPLETED = WM_APP + 0x0002;
constexpr UINT UWM_NAVIGATIONSTARTED   = WM_APP + 0x0003;
constexpr UINT UWM_SOURCECHANGED       = WM_APP + 0x0004;

// UWM_HISTORYCHANGED parameters
//   wparam - This parameter is not used.
//   lparam - This parameter is not used.

// UWM_NAVIGATIONCOMPLETED parameters
//   wparam - is a BOOL value, TRUE for navigation success, FALSE otherwise.
//   lparam - This parameter is not used.

// UWM_NAVIGATIONSTARTED parameters
//   wparam - This parameter is not used.
//   lparam - This parameter is not used.

// UWM_SOURCECHANGED parameters
//   wparam - This parameter is not used.
//   lparam - Pointer to a null-terminated string that is webview's source URI.

