#pragma once

#ifdef WIN32_HEADER_ONLY
#  define WIN32_IMPL_INLINE inline
#else
#  define WIN32_IMPL_INLINE
#endif

// Public headers (forward declaration)
#include "Base.hpp"

#include "Util.hpp"

#include "WindowMap.hpp"
#include "Window.hpp"

#include "ComboBox.hpp"
#include "Dialog.hpp"
#include "DynamicDLL.hpp"
#include "DynamicLayout.hpp"
#include "Edit.hpp"
#include "ImageList.hpp"
#include "ListBox.hpp"
#include "ListView.hpp"
#include "Toolbar.hpp"
#include "TreeView.hpp"

// Implementation
#include "Base.ipp"

#include "Util.ipp"

#include "WindowMap.ipp"
#include "Window.ipp"

#include "ComboBox.ipp"
#include "Dialog.ipp"
#include "DynamicDLL.ipp"
#include "DynamicLayout.ipp"
#include "Edit.ipp"
#include "ImageList.ipp"
#include "ListBox.ipp"
#include "ListView.ipp"
#include "Toolbar.ipp"
#include "TreeView.ipp"