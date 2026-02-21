#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <windowsx.h>
#include <CommCtrl.h>
#include <objidl.h>
#include <gdiplus.h>
#include <VersionHelpers.h>

#include <string>
#include <cwctype>  // for iswspace, iswcntrl
#include <optional>
#include <map>
#include <stdexcept>
#include <vector>
#include <optional>

// #include "win32/GDILeakTracker.hpp"
