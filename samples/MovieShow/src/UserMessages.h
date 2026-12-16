/////////////////////////////
// UserMessages.h
//

#pragma once

// Messages called by CViewList.
constexpr UINT UWM_PLAYMOVIE        = WM_APP + 0x0001;
constexpr UINT UWM_ONSELECTLISTITEM = WM_APP + 0x0002;
constexpr UINT UWM_ONRCLICKLISTITEM = WM_APP + 0x0003;

// Messages called by CTreeList.
constexpr UINT UWM_ONSELECTTREEITEM = WM_APP + 0x0004;
constexpr UINT UWM_GETMOVIESDATA    = WM_APP + 0x0005;
constexpr UINT UWM_ONRCLICKTREEITEM = WM_APP + 0x0006;
constexpr UINT UWM_BOXSETCHANGED    = WM_APP + 0x0007;

