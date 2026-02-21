#include "Base.hpp"

#include "Window.hpp"
#include "WindowMap.hpp"

WIN32_IMPL_INLINE
Window* WindowMap::GetWindow(HWND hwnd) const {
    auto it = m_windowMap.find(hwnd);
    return it != m_windowMap.end() ? it->second : nullptr;
}

WIN32_IMPL_INLINE
void WindowMap::Add(HWND hwnd, Window* window) {
    if (hwnd && !GetWindow(hwnd)) {
        m_windowMap.insert(std::make_pair(hwnd, window));
    }
}

WIN32_IMPL_INLINE
void WindowMap::Clear() {
    for (const auto& pair : m_windowMap) {
        const HWND hwnd = pair.first;
        if (::IsWindow(hwnd)) {
            ::DestroyWindow(hwnd);
        }
    }
    m_windowMap.clear();
}

WIN32_IMPL_INLINE
void WindowMap::Remove(HWND hwnd) {
    m_windowMap.erase(hwnd);
}

WIN32_IMPL_INLINE
void WindowMap::Remove(Window* window) {
    for (auto it = m_windowMap.begin(); it != m_windowMap.end(); ++it) {
        if (window == it->second) {
            m_windowMap.erase(it);
            return;
        }
    }
}

WIN32_IMPL_INLINE
WindowMap& WindowMap::Instance() {
    static WindowMap instance;
    return instance;
}
